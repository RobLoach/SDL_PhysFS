#include <SDL3/SDL.h>
#include <string.h>

#define SDL_PHYSFS_IMPLEMENTATION
#include "SDL_physfs.h"

static SDL_EnumerationResult SDLCALL enumerateCounter(void *userdata, const char *dirname, const char *fname) {
    (void)dirname;
    (void)fname;
    (*(int *)userdata)++;
    return SDL_ENUM_CONTINUE;
}

// Checks that dirname ends in a slash, and that dirname + fname opens.
static SDL_EnumerationResult SDLCALL enumerateOpen(void *userdata, const char *dirname, const char *fname) {
    const size_t length = SDL_strlen(dirname);
    SDL_assert(length > 0 && dirname[length - 1] == '/');

    char *full = NULL;
    SDL_assert(SDL_asprintf(&full, "%s%s", dirname, fname) > 0);
    SDL_IOStream *io = SDL_PhysFS_IOFromFile(full, NULL);
    SDL_assert(io != NULL);
    SDL_CloseIO(io);
    SDL_free(full);

    (*(int *)userdata)++;
    return SDL_ENUM_CONTINUE;
}

// Checks that enumerating the root gives an empty dirname.
static SDL_EnumerationResult SDLCALL enumerateRoot(void *userdata, const char *dirname, const char *fname) {
    (void)fname;
    SDL_assert(SDL_strcmp(dirname, "") == 0);
    (*(int *)userdata)++;
    return SDL_ENUM_CONTINUE;
}

static SDL_EnumerationResult SDLCALL enumerateStop(void *userdata, const char *dirname, const char *fname) {
    (void)dirname;
    (void)fname;
    (*(int *)userdata)++;
    return SDL_ENUM_SUCCESS;
}

static SDL_EnumerationResult SDLCALL enumerateFail(void *userdata, const char *dirname, const char *fname) {
    (void)dirname;
    (void)fname;
    (*(int *)userdata)++;
    SDL_SetError("enumerateFail");
    return SDL_ENUM_FAILURE;
}

// Looks for a name in a NULL-terminated list of filenames.
static bool listContains(char **files, const char *name) {
    for (char **file = files; *file != NULL; file++) {
        if (SDL_strcmp(*file, name) == 0) {
            return true;
        }
    }

    return false;
}

// A calloc() that counts its calls, and fails the one numbered failCallocAt,
// used to make SDL_OpenIO() fail, as it allocates its stream with SDL_calloc().
static bool closeIoCalled = false;

static bool SDLCALL closeIoFlag(void *userdata) {
    (void)userdata;
    closeIoCalled = true;
    return true;
}

static SDL_calloc_func originalCalloc;
static int callocCount = 0;
static int failCallocAt = 0;

static void *SDLCALL failingCalloc(size_t nmemb, size_t size) {
    if (++callocCount == failCallocAt) {
        return NULL;
    }

    return originalCalloc(nmemb, size);
}

// A free() that notes when it is given watchedPointer, to see when PhysFS
// frees a buffer that was handed over to it.
static SDL_free_func originalFree;
static void *watchedPointer = NULL;
static bool watchedFreed = false;

static void SDLCALL trackingFree(void *mem) {
    if (mem != NULL && mem == watchedPointer) {
        watchedFreed = true;
    }

    originalFree(mem);
}

static SDL_malloc_func originalMalloc;
static int mallocCount = 0;
static int failMallocAt = 0;

static void *SDLCALL failingMalloc(size_t size) {
    if (++mallocCount == failMallocAt) {
        return NULL;
    }

    return originalMalloc(size);
}

// A PhysFS archiver for the write directory whose files fail to write or flush
// on demand, as forcing a real disk to do so is not practical. The flags can be
// cleared again afterwards, so that SDL_PhysFS_Quit() can close the files.
#define FAILING_EXTENSION "sdlphysfsfailing"
static bool failingWrite = false;
static bool failingShortWrite = false;
static bool failingFlush = false;

static PHYSFS_sint64 failingIoRead(PHYSFS_Io *io, void *buf, PHYSFS_uint64 len) {
    (void)io;
    (void)buf;
    (void)len;
    PHYSFS_setErrorCode(PHYSFS_ERR_OPEN_FOR_WRITING);
    return -1;
}

static PHYSFS_sint64 failingIoWrite(PHYSFS_Io *io, const void *buffer, PHYSFS_uint64 len) {
    (void)io;
    (void)buffer;
    if (failingWrite) {
        PHYSFS_setErrorCode(PHYSFS_ERR_IO);
        return -1;
    }

    if (failingShortWrite && len > 1) {
        PHYSFS_setErrorCode(PHYSFS_ERR_IO);
        return (PHYSFS_sint64)(len / 2);
    }

    return (PHYSFS_sint64)len;
}

static int failingIoSeek(PHYSFS_Io *io, PHYSFS_uint64 offset) {
    (void)io;
    (void)offset;
    return 1;
}

static PHYSFS_sint64 failingIoTell(PHYSFS_Io *io) {
    (void)io;
    return 0;
}

static PHYSFS_sint64 failingIoLength(PHYSFS_Io *io) {
    (void)io;
    return 0;
}

static PHYSFS_Io *failingIoDuplicate(PHYSFS_Io *io) {
    (void)io;
    PHYSFS_setErrorCode(PHYSFS_ERR_UNSUPPORTED);
    return NULL;
}

static int failingIoFlush(PHYSFS_Io *io) {
    (void)io;
    if (failingFlush) {
        PHYSFS_setErrorCode(PHYSFS_ERR_IO);
        return 0;
    }

    return 1;
}

static void failingIoDestroy(PHYSFS_Io *io) {
    SDL_free(io);
}

static void *failingOpenArchive(PHYSFS_Io *io, const char *name, int forWrite, int *claimed) {
    // Only claim the write directory made for this archiver, and leave
    // everything else to the real archivers.
    const char *ext = SDL_strrchr(name, '.');
    if (!forWrite || ext == NULL || SDL_strcmp(ext + 1, FAILING_EXTENSION) != 0) {
        return NULL;
    }

    *claimed = 1;
    return io;
}

static PHYSFS_EnumerateCallbackResult failingEnumerate(void *opaque, const char *dirname, PHYSFS_EnumerateCallback cb, const char *origdir, void *callbackdata) {
    (void)opaque;
    (void)dirname;
    (void)cb;
    (void)origdir;
    (void)callbackdata;
    return PHYSFS_ENUM_OK;
}

static PHYSFS_Io *failingOpenRead(void *opaque, const char *fnm) {
    (void)opaque;
    (void)fnm;
    PHYSFS_setErrorCode(PHYSFS_ERR_NOT_FOUND);
    return NULL;
}

static PHYSFS_Io *failingOpenWrite(void *opaque, const char *filename) {
    (void)opaque;
    (void)filename;
    PHYSFS_Io *io = (PHYSFS_Io *)SDL_calloc(1, sizeof(PHYSFS_Io));
    if (io == NULL) {
        PHYSFS_setErrorCode(PHYSFS_ERR_OUT_OF_MEMORY);
        return NULL;
    }

    io->read = failingIoRead;
    io->write = failingIoWrite;
    io->seek = failingIoSeek;
    io->tell = failingIoTell;
    io->length = failingIoLength;
    io->duplicate = failingIoDuplicate;
    io->flush = failingIoFlush;
    io->destroy = failingIoDestroy;
    return io;
}

static int failingRemove(void *opaque, const char *filename) {
    (void)opaque;
    (void)filename;
    PHYSFS_setErrorCode(PHYSFS_ERR_UNSUPPORTED);
    return 0;
}

static int failingStat(void *opaque, const char *fn, PHYSFS_Stat *stat) {
    (void)opaque;
    (void)fn;
    (void)stat;
    PHYSFS_setErrorCode(PHYSFS_ERR_NOT_FOUND);
    return 0;
}

static void failingCloseArchive(void *opaque) {
    // The archive owns the PhysFS_Io of the file it was opened on.
    PHYSFS_Io *io = (PHYSFS_Io *)opaque;
    io->destroy(io);
}

static const PHYSFS_Archiver failingArchiver = {
    0,
    { FAILING_EXTENSION, "Fails to write on demand", "SDL_PhysFS", "https://github.com/RobLoach/SDL_PhysFS", 0 },
    failingOpenArchive,
    failingEnumerate,
    failingOpenRead,
    failingOpenWrite,
    failingOpenWrite,
    failingRemove,
    failingRemove,
    failingStat,
    failingCloseArchive,
};

int main(int argc, char *argv[]) {
    // Write into the directory given by CTest, rather than the real user pref
    // path, so that running the tests leaves nothing behind.
    const char *writeRoot = argc > 1 ? argv[1] : "write";

    // SDL_Init
    SDL_assert(SDL_Init(0));

    // SDL_PhysFS_Quit does nothing, and succeeds, before PhysFS was ever
    // initialized.
    SDL_assert(SDL_PhysFS_Quit());
    SDL_assert(SDL_PhysFS_WasInit() == false);

    // Archive types are not known before PhysFS was ever initialized, which
    // reports an error rather than crashing.
    SDL_ClearError();
    SDL_assert(SDL_PhysFS_GetArchiveTypes(NULL) == NULL);
    SDL_assert(SDL_strstr(SDL_GetError(), "not initialized") != NULL);
    SDL_ClearError();
    SDL_assert(SDL_PhysFS_IsArchive("test.zip") == false);
    SDL_assert(SDL_strstr(SDL_GetError(), "not initialized") != NULL);

    // SDL_PhysFS_Init / SDL_PhysFS_Quit cycle, with a storage that is only
    // ready while PhysFS is initialized.
    {
        SDL_Storage *storage = SDL_PhysFS_OpenStorage();
        SDL_assert(storage != NULL);
        SDL_assert(SDL_PhysFS_WasInit() == false);
        SDL_assert(SDL_StorageReady(storage) == false);
        SDL_assert(SDL_PhysFS_Init(argv[0]));
        SDL_assert(SDL_PhysFS_WasInit());
        SDL_assert(SDL_StorageReady(storage));
        SDL_assert(SDL_PhysFS_Quit());
        SDL_assert(SDL_PhysFS_WasInit() == false);
        SDL_assert(SDL_StorageReady(storage) == false);

        // Initializing again does nothing, and succeeds.
        SDL_assert(SDL_PhysFS_Init(argv[0]));
        SDL_assert(SDL_PhysFS_Init(argv[0]));
        SDL_assert(SDL_PhysFS_WasInit());
        SDL_assert(SDL_PhysFS_Quit());
        SDL_assert(SDL_PhysFS_WasInit() == false);

        // PhysFS initialized directly is seen as well, and used as it is.
        SDL_assert(PHYSFS_init(argv[0]));
        SDL_assert(SDL_PhysFS_WasInit());
        SDL_assert(SDL_PhysFS_Init(argv[0]));
        SDL_assert(PHYSFS_deinit());
        SDL_assert(SDL_PhysFS_WasInit() == false);
        SDL_assert(SDL_CloseStorage(storage));
    }

    // Archive types are only known while PhysFS is initialized.
    SDL_ClearError();
    SDL_assert(SDL_PhysFS_GetArchiveTypes(NULL) == NULL);
    SDL_assert(SDL_GetError()[0] != '\0');
    SDL_assert(SDL_PhysFS_IsArchive("test.zip") == false);

    // SDL_PhysFS_Init
    SDL_assert(SDL_PhysFS_Init(argv[0]));

    // SDL_PhysFS_MountPrefPath keeps SDL's own error when the pref path fails,
    // rather than appending an unrelated PhysFS error to it, and leaves the
    // write directory alone.
    SDL_ClearError();
    SDL_assert(SDL_PhysFS_MountPrefPath("SDL_PhysFS", NULL, "pref") == false);
    SDL_assert(SDL_strstr(SDL_GetError(), "app") != NULL);
    SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
    SDL_assert(SDL_strstr(SDL_GetError(), "SDL_physfs.h") == NULL);
    SDL_assert(SDL_PhysFS_GetWriteDirectory() == NULL);

    // SDL_PhysFS_MountPrefPath mounts the pref path, and writes to it.
    {
        char *prefPath = SDL_GetPrefPath("SDL_PhysFS", "Test");
        SDL_assert(prefPath != NULL);
        SDL_assert(SDL_PhysFS_MountPrefPath("SDL_PhysFS", "Test", "pref"));
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetMountPoint(prefPath), "pref/") == 0);
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetWriteDirectory(), prefPath) == 0);

        // SDL_PhysFS_SetWriteDirectory / SDL_PhysFS_GetWriteDirectory, swapping
        // the pref path for the test's own write directory.
        SDL_assert(SDL_PhysFS_Unmount(prefPath));
        SDL_free(prefPath);
        SDL_assert(SDL_CreateDirectory(writeRoot));
        SDL_assert(SDL_PhysFS_SetWriteDirectory(writeRoot));
        SDL_assert(SDL_PhysFS_Mount(writeRoot, "pref", true));
        SDL_assert(SDL_PhysFS_GetWriteDirectory() != NULL);
        SDL_assert(SDL_strlen(SDL_PhysFS_GetWriteDirectory()) > 0);
    }

    // SDL_PhysFS_Mount
    SDL_assert(SDL_PhysFS_Mount("resources", "res", true));

    // SDL_PhysFS_LoadBMP
    {
        SDL_Surface *bmp = SDL_PhysFS_LoadBMP("res/test.bmp");
        SDL_assert(bmp != NULL);
        SDL_assert(bmp->w == 250);
        SDL_assert(bmp->h == 239);
        SDL_DestroySurface(bmp);
    }

#if !SDL_VERSION_ATLEAST(3, 6, 0)
    // SDL_PhysFS_LoadJPG reports the SDL version it needs, without a PhysFS
    // error appended to it.
    SDL_assert(SDL_PhysFS_LoadJPG("res/test.bmp") == NULL);
    SDL_assert(SDL_strstr(SDL_GetError(), "requires SDL 3.6.0") != NULL);
    SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
#endif

    // SDL_PhysFS_LoadFile
    {
        size_t size;
        const char *text = (const char *)SDL_PhysFS_LoadFile("res/test.txt", &size);
        SDL_assert(text != NULL);
        SDL_assert(size >= 12);
        SDL_assert(memcmp(text, "Hello, World", 12) == 0);
        SDL_free((void *)text);
    }

    // SDL_PhysFS_LoadFile with NULL datasize
    {
        void *data = SDL_PhysFS_LoadFile("res/test.txt", NULL);
        SDL_assert(data != NULL);
        SDL_free(data);
    }

    // SDL_PhysFS_LoadWAV
    {
        SDL_AudioSpec wavSpec;
        Uint32 wavLength;
        Uint8 *wavBuffer;
        SDL_assert(SDL_PhysFS_LoadWAV("res/test.wav", &wavSpec, &wavBuffer, &wavLength));
        SDL_assert(wavBuffer != NULL);
        SDL_assert(wavLength > 200);
        SDL_assert(wavSpec.channels >= 2);
        SDL_free(wavBuffer);
    }

    // SDL_PhysFS_IOFromFile
    {
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        SDL_assert(io != NULL);
        SDL_assert(SDL_GetIOSize(io) > 0);
        SDL_CloseIO(io);
    }

    // Reading to the end of an IOStream reports SDL_IO_STATUS_EOF
    {
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        SDL_assert(io != NULL);
        char buffer[256];
        while (SDL_ReadIO(io, buffer, sizeof(buffer)) > 0) {
            // Keep reading until the end of the file.
        }
        SDL_assert(SDL_GetIOStatus(io) == SDL_IO_STATUS_EOF);
        SDL_CloseIO(io);
    }

    // Seeking an IOStream, which exercises the SDL_PhysFS_SeekIO() callback
    // through every SDL_IOWhence. res/test.txt is the 13 bytes "Hello, World!".
    {
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        SDL_assert(io != NULL);
        SDL_assert(SDL_GetIOSize(io) == 13);

        char buffer[16];

        // A fresh stream sits at the start of the file.
        SDL_assert(SDL_TellIO(io) == 0);

        // SDL_IO_SEEK_SET seeks from the start.
        SDL_assert(SDL_SeekIO(io, 7, SDL_IO_SEEK_SET) == 7);
        SDL_assert(SDL_ReadIO(io, buffer, 5) == 5);
        SDL_assert(memcmp(buffer, "World", 5) == 0);

        // SDL_IO_SEEK_CUR with a zero offset reports the position without
        // moving it, which is the path SDL_TellIO() takes.
        SDL_assert(SDL_SeekIO(io, 0, SDL_IO_SEEK_CUR) == 12);
        SDL_assert(SDL_SeekIO(io, 0, SDL_IO_SEEK_CUR) == 12);

        // SDL_IO_SEEK_CUR seeks backwards and forwards from there.
        SDL_assert(SDL_SeekIO(io, -5, SDL_IO_SEEK_CUR) == 7);
        SDL_assert(SDL_ReadIO(io, buffer, 1) == 1);
        SDL_assert(buffer[0] == 'W');
        SDL_assert(SDL_SeekIO(io, 4, SDL_IO_SEEK_CUR) == 12);
        SDL_assert(SDL_ReadIO(io, buffer, 1) == 1);
        SDL_assert(buffer[0] == '!');

        // SDL_IO_SEEK_END seeks from the end of the file.
        SDL_assert(SDL_SeekIO(io, 0, SDL_IO_SEEK_END) == 13);
        SDL_assert(SDL_SeekIO(io, -6, SDL_IO_SEEK_END) == 7);
        SDL_assert(SDL_ReadIO(io, buffer, 5) == 5);
        SDL_assert(memcmp(buffer, "World", 5) == 0);

        // Seeking back to the start still works after reaching the end.
        SDL_assert(SDL_SeekIO(io, 0, SDL_IO_SEEK_END) == 13);
        SDL_assert(SDL_SeekIO(io, 0, SDL_IO_SEEK_SET) == 0);
        SDL_assert(SDL_ReadIO(io, buffer, 5) == 5);
        SDL_assert(memcmp(buffer, "Hello", 5) == 0);

        // Seeking before the start of the file fails, whichever whence asks
        // for it, and leaves the position where it was.
        SDL_assert(SDL_SeekIO(io, -1, SDL_IO_SEEK_SET) == -1);
        SDL_assert(SDL_strstr(SDL_GetError(), "seek past start of file") != NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
        SDL_assert(SDL_SeekIO(io, -100, SDL_IO_SEEK_CUR) == -1);
        SDL_assert(SDL_SeekIO(io, -100, SDL_IO_SEEK_END) == -1);
        SDL_assert(SDL_TellIO(io) == 5);

        // Offsets that would overflow a signed 64-bit position fail cleanly,
        // and leave the position where it was.
        SDL_assert(SDL_SeekIO(io, SDL_MAX_SINT64, SDL_IO_SEEK_CUR) == -1);
        SDL_assert(SDL_strstr(SDL_GetError(), "out of range") != NULL);
        SDL_assert(SDL_SeekIO(io, SDL_MAX_SINT64, SDL_IO_SEEK_END) == -1);
        SDL_assert(SDL_strstr(SDL_GetError(), "out of range") != NULL);
        SDL_assert(SDL_SeekIO(io, SDL_MIN_SINT64, SDL_IO_SEEK_CUR) == -1);
        SDL_assert(SDL_SeekIO(io, SDL_MIN_SINT64, SDL_IO_SEEK_END) == -1);
        SDL_assert(SDL_TellIO(io) == 5);

        // An invalid whence is reported as an invalid parameter.
        SDL_assert(SDL_SeekIO(io, 0, (SDL_IOWhence)42) == -1);
        SDL_assert(SDL_strstr(SDL_GetError(), "whence") != NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
        SDL_assert(SDL_TellIO(io) == 5);

        SDL_CloseIO(io);
    }

    // Writing to a stream opened for reading fails, and keeps the PhysFS error
    // rather than reporting the stream as ready.
    {
        PHYSFS_File *handle = PHYSFS_openRead("res/test.txt");
        SDL_assert(handle != NULL);
        SDL_IOStream *io = SDL_PhysFS_IOFromHandle(handle);
        SDL_assert(io != NULL);
        SDL_assert(SDL_WriteIO(io, "data", 4) == 0);
        SDL_assert(SDL_GetIOStatus(io) == SDL_IO_STATUS_READONLY);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to write file") != NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), PHYSFS_getErrorByCode(PHYSFS_ERR_OPEN_FOR_READING)) != NULL);
        SDL_CloseIO(io);
    }

    // A short read at the end of the file is not an error.
    {
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        SDL_assert(io != NULL);
        char buffer[64];
        SDL_assert(SDL_ReadIO(io, buffer, sizeof(buffer)) == 13);
        SDL_assert(SDL_GetIOStatus(io) != SDL_IO_STATUS_ERROR);
        SDL_assert(SDL_ReadIO(io, buffer, sizeof(buffer)) == 0);
        SDL_assert(SDL_GetIOStatus(io) == SDL_IO_STATUS_EOF);
        SDL_CloseIO(io);
    }

    // Reading a write-only stream sets an SDL error.
    {
        PHYSFS_File *handle = PHYSFS_openWrite("readfail.txt");
        SDL_assert(handle != NULL);
        SDL_IOStream *io = SDL_PhysFS_IOFromHandle(handle);
        SDL_assert(io != NULL);
        char buffer[4];
        SDL_assert(SDL_ReadIO(io, buffer, sizeof(buffer)) == 0);
        SDL_assert(SDL_GetIOStatus(io) == SDL_IO_STATUS_WRITEONLY);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to read file") != NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), PHYSFS_getErrorByCode(PHYSFS_ERR_OPEN_FOR_WRITING)) != NULL);
        SDL_assert(SDL_CloseIO(io));
        SDL_assert(SDL_PhysFS_RemovePath("readfail.txt"));
    }

    // IO callbacks set an error when given a NULL handle.
    {
        char buffer[4];
        SDL_IOStatus status;

        SDL_ClearError();
        SDL_assert(SDL_PhysFS_GetIOSize(NULL) == -1);
        SDL_assert(SDL_GetError()[0] != '\0');

        SDL_ClearError();
        SDL_assert(SDL_PhysFS_SeekIO(NULL, 0, SDL_IO_SEEK_SET) == -1);
        SDL_assert(SDL_GetError()[0] != '\0');

        SDL_ClearError();
        status = SDL_IO_STATUS_READY;
        SDL_assert(SDL_PhysFS_ReadIO(NULL, buffer, sizeof(buffer), &status) == 0);
        SDL_assert(status == SDL_IO_STATUS_ERROR);
        SDL_assert(SDL_GetError()[0] != '\0');

        SDL_ClearError();
        status = SDL_IO_STATUS_READY;
        SDL_assert(SDL_PhysFS_WriteIO(NULL, "data", 4, &status) == 0);
        SDL_assert(status == SDL_IO_STATUS_ERROR);
        SDL_assert(SDL_GetError()[0] != '\0');

        SDL_ClearError();
        status = SDL_IO_STATUS_READY;
        SDL_assert(SDL_PhysFS_FlushIO(NULL, &status) == false);
        SDL_assert(status == SDL_IO_STATUS_ERROR);
        SDL_assert(SDL_GetError()[0] != '\0');

        SDL_ClearError();
        SDL_assert(SDL_PhysFS_CloseIO(NULL) == false);
        SDL_assert(SDL_GetError()[0] != '\0');
    }

    // The PhysFS allocator callbacks refuse sizes that cannot be allocated,
    // rather than truncating them to a size_t on 32-bit platforms.
    SDL_assert(SDL_PhysFS_AllocatorMalloc(SDL_MAX_UINT64) == NULL);
    SDL_assert(SDL_PhysFS_AllocatorRealloc(NULL, SDL_MAX_UINT64) == NULL);

    // SDL_PhysFS_SaveFile and read-back
    SDL_assert(SDL_PhysFS_SaveFile("test.txt", "Hello World!", 12));
    {
        size_t datasize;
        const char *data = (const char *)SDL_PhysFS_LoadFile("pref/test.txt", &datasize);
        SDL_assert(data != NULL);
        SDL_assert(datasize == 12);
        SDL_assert(memcmp(data, "Hello World!", 12) == 0);
        SDL_free((void *)data);
    }

    // SDL_PhysFS_SaveFile with a size of 0 writes an empty file, which
    // SDL_PhysFS_LoadFile() then reads back as empty.
    {
        SDL_assert(SDL_PhysFS_SaveFile("empty.txt", NULL, 0));
        SDL_assert(SDL_PhysFS_GetPathInfo("pref/empty.txt", NULL) == true);

        size_t datasize = 123;
        void *data = SDL_PhysFS_LoadFile("pref/empty.txt", &datasize);
        SDL_assert(data != NULL);
        SDL_assert(datasize == 0);
        SDL_free(data);
    }

    // An empty write truncates a file that already has contents.
    {
        SDL_assert(SDL_PhysFS_SaveFile("empty.txt", "data", 4));
        SDL_assert(SDL_PhysFS_SaveFile("empty.txt", NULL, 0));

        size_t datasize = 123;
        void *data = SDL_PhysFS_LoadFile("pref/empty.txt", &datasize);
        SDL_assert(data != NULL);
        SDL_assert(datasize == 0);
        SDL_free(data);

        SDL_assert(SDL_PhysFS_RemovePath("empty.txt"));
    }

    // SDL_PhysFS_LoadFile zeroes datasize when the buffer for an empty file
    // cannot be allocated.
    {
        SDL_assert(SDL_PhysFS_SaveFile("empty.txt", NULL, 0));

        SDL_calloc_func callocFunc;
        SDL_realloc_func reallocFunc;
        SDL_free_func freeFunc;
        SDL_GetMemoryFunctions(&originalMalloc, &callocFunc, &reallocFunc, &freeFunc);
        SDL_assert(SDL_SetMemoryFunctions(failingMalloc, callocFunc, reallocFunc, freeFunc));

        // PhysFS allocates through SDL as well, so count the calls a
        // successful load makes, and fail only the last one, which is the
        // empty buffer.
        size_t datasize = 123;
        mallocCount = 0;
        void *data = SDL_PhysFS_LoadFile("pref/empty.txt", &datasize);
        SDL_assert(data != NULL);
        SDL_free(data);
        SDL_assert(mallocCount > 0);

        datasize = 123;
        failMallocAt = mallocCount;
        mallocCount = 0;
        SDL_ClearError();
        data = SDL_PhysFS_LoadFile("pref/empty.txt", &datasize);
        failMallocAt = 0;
        SDL_assert(SDL_SetMemoryFunctions(originalMalloc, callocFunc, reallocFunc, freeFunc));
        SDL_assert(data == NULL);
        SDL_assert(datasize == 0);
        SDL_assert(SDL_GetError()[0] != '\0');

        SDL_assert(SDL_PhysFS_RemovePath("empty.txt"));
    }

    // A NULL buffer is only allowed when nothing is being written.
    SDL_assert(SDL_PhysFS_SaveFile("invalid.txt", NULL, 4) == false);
    SDL_assert(SDL_PhysFS_GetPathInfo("pref/invalid.txt", NULL) == false);
    SDL_assert(SDL_PhysFS_SaveFile(NULL, "data", 4) == false);

    // SDL_PhysFS_MountFromMem
    {
        size_t zipSize;
        void *zipData = SDL_PhysFS_LoadFile("res/test.zip", &zipSize);
        SDL_assert(zipData != NULL);
        SDL_assert(SDL_PhysFS_MountFromMem(zipData, zipSize, "test.zip", "zip", false));
        SDL_assert(SDL_PhysFS_GetPathInfo("zip/test.txt", NULL));

        // A NULL buffer is rejected.
        SDL_assert(SDL_PhysFS_MountFromMem(NULL, zipSize, "null.zip", "null", false) == false);

        // Mounting the same newdir again fails, rather than silently doing nothing.
        SDL_assert(SDL_PhysFS_MountFromMem(zipData, zipSize, "test.zip", "zip2", false) == false);
        {
            size_t size;
            const char *text = (const char *)SDL_PhysFS_LoadFile("zip/test.txt", &size);
            SDL_assert(text != NULL);
            SDL_assert(memcmp(text, "Hello, World", 12) == 0);
            SDL_free((void *)text);
        }
        SDL_assert(SDL_PhysFS_Unmount("test.zip"));
        SDL_free(zipData);
    }

    // SDL_PhysFS_Mount_IO
    {
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("res/test.zip", NULL);
        SDL_assert(io != NULL);
        SDL_assert(SDL_PhysFS_Mount_IO(io, "testio.zip", "zipio", true));
        SDL_assert(SDL_PhysFS_GetPathInfo("zipio/test.txt", NULL));

        // Mounting the same newdir again fails, and still closes the stream.
        SDL_IOStream *io2 = SDL_PhysFS_IOFromFile("res/test.zip", NULL);
        SDL_assert(io2 != NULL);
        SDL_assert(SDL_PhysFS_Mount_IO(io2, "testio.zip", "zipio2", true) == false);
        {
            size_t size;
            const char *text = (const char *)SDL_PhysFS_LoadFile("zipio/test.txt", &size);
            SDL_assert(text != NULL);
            SDL_assert(memcmp(text, "Hello, World", 12) == 0);
            SDL_free((void *)text);
        }
        SDL_assert(SDL_PhysFS_Unmount("testio.zip"));
    }

    // SDL_PhysFS_MountFromMem with free_on_unmount hands the buffer to
    // PhysFS, which frees it on unmount.
    {
        SDL_malloc_func mallocFunc;
        SDL_calloc_func callocFunc;
        SDL_realloc_func reallocFunc;
        SDL_free_func freeFunc;
        SDL_GetMemoryFunctions(&mallocFunc, &callocFunc, &reallocFunc, &freeFunc);
        originalFree = freeFunc;
        SDL_assert(SDL_SetMemoryFunctions(mallocFunc, callocFunc, reallocFunc, trackingFree));

        size_t zipSize;
        void *zipData = SDL_PhysFS_LoadFile("res/test.zip", &zipSize);
        SDL_assert(zipData != NULL);
        SDL_assert(SDL_PhysFS_MountFromMem(zipData, zipSize, "testex.zip", "zipex", true));
        SDL_assert(SDL_PhysFS_GetPathInfo("zipex/test.txt", NULL));

        // Mounting the same newdir again fails, and leaves the buffer with the
        // caller, so this one is freed here.
        void *again = SDL_PhysFS_LoadFile("res/test.zip", NULL);
        SDL_assert(again != NULL);
        watchedPointer = again;
        watchedFreed = false;
        SDL_assert(SDL_PhysFS_MountFromMem(again, zipSize, "testex.zip", "zipex2", true) == false);
        SDL_assert(watchedFreed == false);
        watchedPointer = NULL;
        SDL_free(again);

        // Unmounting frees the buffer that was handed over.
        watchedPointer = zipData;
        watchedFreed = false;
        SDL_assert(SDL_PhysFS_Unmount("testex.zip"));
        SDL_assert(watchedFreed);

        // Data that is not an archive fails to mount, and is not freed either.
        char notArchive[] = "not an archive";
        void *plain = SDL_malloc(sizeof(notArchive));
        SDL_assert(plain != NULL);
        SDL_memcpy(plain, notArchive, sizeof(notArchive));
        watchedPointer = plain;
        watchedFreed = false;
        SDL_assert(SDL_PhysFS_MountFromMem(plain, sizeof(notArchive), "plain.zip", "plain", true) == false);
        SDL_assert(watchedFreed == false);
        watchedPointer = NULL;
        SDL_free(plain);

        SDL_assert(SDL_SetMemoryFunctions(mallocFunc, callocFunc, reallocFunc, freeFunc));
    }

    // SDL_PhysFS_Mount_IO closes the stream on invalid parameters too.
    {
        SDL_IOStreamInterface iface;
        SDL_INIT_INTERFACE(&iface);
        iface.close = closeIoFlag;
        closeIoCalled = false;
        SDL_IOStream *io = SDL_OpenIO(&iface, NULL);
        SDL_assert(io != NULL);
        SDL_assert(SDL_PhysFS_Mount_IO(io, NULL, "nullio", true) == false);
        SDL_assert(closeIoCalled);
    }

    // SDL_PhysFS_CreateDirectory / SDL_PhysFS_RemovePath
    {
        // SDL_PhysFS_SaveFile() cannot create missing parent directories, so
        // the directory has to exist before writing into it.
        SDL_assert(SDL_PhysFS_CreateDirectory("saves"));

        // Creating a directory that already exists is not an error.
        SDL_assert(SDL_PhysFS_CreateDirectory("saves"));

        SDL_assert(SDL_PhysFS_SaveFile("saves/slot1.sav", "save", 4));
        SDL_assert(SDL_PhysFS_GetPathInfo("pref/saves/slot1.sav", NULL) == true);

        // Paths here are relative to the write directory, whereas
        // SDL_PhysFS_GetPathInfo(, NULL) searches the mounted tree, where the write
        // directory sits at pref.
        SDL_assert(SDL_PhysFS_RemovePath("saves/slot1.sav"));
        SDL_assert(SDL_PhysFS_GetPathInfo("pref/saves/slot1.sav", NULL) == false);

        // The directory is empty now, so it can be removed too.
        SDL_assert(SDL_PhysFS_RemovePath("saves"));
        SDL_assert(SDL_PhysFS_GetPathInfo("pref/saves", NULL) == false);

        // Removing something that is not there fails.
        SDL_assert(SDL_PhysFS_RemovePath("saves/slot1.sav") == false);

        // NULL paths are rejected rather than passed through.
        SDL_assert(SDL_PhysFS_CreateDirectory(NULL) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
        SDL_assert(SDL_PhysFS_RemovePath(NULL) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
    }

    // Testing for existence, through SDL_PhysFS_GetPathInfo() with no info
    SDL_assert(SDL_PhysFS_GetPathInfo("res/test.bmp", NULL) == true);
    SDL_assert(SDL_PhysFS_GetPathInfo("res/notfound.txt", NULL) == false);
    SDL_ClearError();
    SDL_assert(SDL_PhysFS_GetPathInfo(NULL, NULL) == false);
    SDL_assert(SDL_GetError()[0] != '\0');

    // SDL_PhysFS_GetPathInfo
    {
        SDL_PathInfo info;

        // A regular file reports its type, size and modification time.
        SDL_assert(SDL_PhysFS_GetPathInfo("res/test.txt", &info));
        SDL_assert(info.type == SDL_PATHTYPE_FILE);
        SDL_assert(info.size == 13u);
        SDL_assert(info.modify_time > 0);

        // A directory reports no size. Unlike SDL_PhysFS_GetPathInfo(, NULL), which is
        // true for both of these, the type tells the two apart.
        SDL_assert(SDL_PhysFS_GetPathInfo("res", &info));
        SDL_assert(info.type == SDL_PATHTYPE_DIRECTORY);
        SDL_assert(info.size == 0u);
        SDL_assert(SDL_PhysFS_GetPathInfo("res", NULL) == true);

        // Files inside an archive are reported the same way.
        SDL_assert(SDL_PhysFS_GetPathInfo("res/test.zip", &info));
        SDL_assert(info.type == SDL_PATHTYPE_FILE);
        SDL_assert(info.size > 0u);

        // A NULL info only tests for existence.
        SDL_assert(SDL_PhysFS_GetPathInfo("res/test.txt", NULL) == true);
        SDL_assert(SDL_PhysFS_GetPathInfo("res/notfound.txt", NULL) == false);

        // Missing paths fail, and clear the struct rather than leaving it as it
        // was found.
        SDL_assert(SDL_PhysFS_GetPathInfo("res/notfound.txt", &info) == false);
        SDL_assert(info.type == SDL_PATHTYPE_NONE);
        SDL_assert(info.size == 0u);
        SDL_assert(info.modify_time == 0);

        // NULL paths are rejected rather than passed through.
        SDL_assert(SDL_PhysFS_GetPathInfo(NULL, &info) == false);
        SDL_assert(SDL_PhysFS_GetPathInfo(NULL, NULL) == false);
    }

    // SDL_PhysFS_GetVersion
    SDL_assert(SDL_PhysFS_GetVersion() > 2);

    // SDL_PhysFS_GlobDirectory lists a directory's own entries with "*".
    int resourceCount = 0;
    {
        char **files = SDL_PhysFS_GlobDirectory("res", "*", 0, &resourceCount);
        SDL_assert(files != NULL);

        // Assert on the resources the tests actually depend on, rather than on
        // a hard-coded total that breaks whenever a file is added to
        // test/resources/.
        SDL_assert(listContains(files, "test.bmp"));
        SDL_assert(listContains(files, "test.txt"));
        SDL_assert(listContains(files, "test.wav"));
        SDL_assert(listContains(files, "test.zip"));
        SDL_assert(listContains(files, "notfound.txt") == false);
        SDL_assert(resourceCount >= 4);

        SDL_free(files);
    }

    // SDL_PhysFS_EnumerateDirectory walks the same entries.
    {
        int count = 0;
        SDL_assert(SDL_PhysFS_EnumerateDirectory("res", enumerateCounter, &count));
        SDL_assert(count == resourceCount);

        // dirname ends in a slash, so dirname + fname is a usable path,
        // whether or not the caller passed a trailing slash.
        count = 0;
        SDL_assert(SDL_PhysFS_EnumerateDirectory("res", enumerateOpen, &count));
        SDL_assert(count == resourceCount);
        count = 0;
        SDL_assert(SDL_PhysFS_EnumerateDirectory("res/", enumerateOpen, &count));
        SDL_assert(count == resourceCount);

        // The root gives an empty dirname, so names stay relative.
        count = 0;
        SDL_assert(SDL_PhysFS_EnumerateDirectory("", enumerateRoot, &count));
        SDL_assert(count >= 1);
        count = 0;
        SDL_assert(SDL_PhysFS_EnumerateDirectory("/", enumerateRoot, &count));
        SDL_assert(count >= 1);

        // SDL_ENUM_SUCCESS stops early and succeeds.
        count = 0;
        SDL_assert(SDL_PhysFS_EnumerateDirectory("res", enumerateStop, &count) == true);
        SDL_assert(count == 1);

        // SDL_ENUM_FAILURE stops early, fails, and keeps the callback's error.
        count = 0;
        SDL_ClearError();
        SDL_assert(SDL_PhysFS_EnumerateDirectory("res", enumerateFail, &count) == false);
        SDL_assert(count == 1);
        SDL_assert(SDL_strcmp(SDL_GetError(), "enumerateFail") == 0);

        // NULL arguments are rejected.
        SDL_assert(SDL_PhysFS_EnumerateDirectory(NULL, enumerateCounter, &count) == false);
        SDL_assert(SDL_PhysFS_EnumerateDirectory("res", NULL, &count) == false);
    }

    // SDL_PhysFS_GlobDirectory, over a tree built in the write directory.
    {
        SDL_assert(SDL_PhysFS_CreateDirectory("glob/sub/deep"));
        SDL_assert(SDL_PhysFS_SaveFile("glob/a.txt", "a", 1));
        SDL_assert(SDL_PhysFS_SaveFile("glob/b.dat", "b", 1));
        SDL_assert(SDL_PhysFS_SaveFile("glob/sub/c.txt", "c", 1));
        SDL_assert(SDL_PhysFS_SaveFile("glob/sub/deep/D.TXT", "d", 1));

        // No pattern lists the whole tree, relative to the given path.
        int count = -1;
        char **files = SDL_PhysFS_GlobDirectory("pref/glob", NULL, 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 6);
        SDL_assert(files[count] == NULL);
        SDL_assert(listContains(files, "a.txt"));
        SDL_assert(listContains(files, "b.dat"));
        SDL_assert(listContains(files, "sub"));
        SDL_assert(listContains(files, "sub/c.txt"));
        SDL_assert(listContains(files, "sub/deep"));
        SDL_assert(listContains(files, "sub/deep/D.TXT"));
        SDL_free(files);

        // A trailing slash on the path makes no difference.
        files = SDL_PhysFS_GlobDirectory("pref/glob/", NULL, 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 6);
        SDL_assert(listContains(files, "sub/c.txt"));
        SDL_free(files);

        // A wildcard does not cross a path separator.
        files = SDL_PhysFS_GlobDirectory("pref/glob", "*.txt", 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 1);
        SDL_assert(SDL_strcmp(files[0], "a.txt") == 0);
        SDL_free(files);

        // The pattern's own separators descend into subdirectories.
        files = SDL_PhysFS_GlobDirectory("pref/glob", "*/*.txt", 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 1);
        SDL_assert(SDL_strcmp(files[0], "sub/c.txt") == 0);
        SDL_free(files);

        // '?' matches a single character.
        files = SDL_PhysFS_GlobDirectory("pref/glob", "?.dat", 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 1);
        SDL_assert(SDL_strcmp(files[0], "b.dat") == 0);
        SDL_free(files);

        // Matching is case sensitive, unless asked otherwise.
        files = SDL_PhysFS_GlobDirectory("pref/glob", "sub/deep/*.txt", 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 0);
        SDL_assert(files[0] == NULL);
        SDL_free(files);
        files = SDL_PhysFS_GlobDirectory("pref/glob", "sub/deep/*.txt", SDL_GLOB_CASEINSENSITIVE, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 1);
        SDL_assert(SDL_strcmp(files[0], "sub/deep/D.TXT") == 0);
        SDL_free(files);

        // Archives are searched like any other directory, and count may be NULL.
        files = SDL_PhysFS_GlobDirectory("res", "*.zip", 0, NULL);
        SDL_assert(files != NULL);
        SDL_assert(listContains(files, "test.zip"));
        SDL_free(files);

        // The root gives paths relative to the root, whether "", "/" or NULL.
        const char *roots[] = { "", "/", NULL };
        for (size_t i = 0; i < SDL_arraysize(roots); i++) {
            files = SDL_PhysFS_GlobDirectory(roots[i], "pref/glob/*.txt", 0, &count);
            SDL_assert(files != NULL);
            SDL_assert(count == 1);
            SDL_assert(SDL_strcmp(files[0], "pref/glob/a.txt") == 0);
            SDL_free(files);
        }

        // Relative paths are rejected.
        files = SDL_PhysFS_GlobDirectory("pref/../res", NULL, 0, &count);
        SDL_assert(files == NULL);
        SDL_assert(count == 0);

        SDL_assert(SDL_PhysFS_RemovePath("glob/sub/deep/D.TXT"));
        SDL_assert(SDL_PhysFS_RemovePath("glob/sub/deep"));
        SDL_assert(SDL_PhysFS_RemovePath("glob/sub/c.txt"));
        SDL_assert(SDL_PhysFS_RemovePath("glob/sub"));
        SDL_assert(SDL_PhysFS_RemovePath("glob/b.dat"));
        SDL_assert(SDL_PhysFS_RemovePath("glob/a.txt"));
        SDL_assert(SDL_PhysFS_RemovePath("glob"));
    }

    // SDL_PhysFS_IOFromFile writes and appends to files in the write
    // directory, which is mounted at pref.
    {
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("stream.txt", "w");
        SDL_assert(io != NULL);
        SDL_assert(SDL_WriteIO(io, "Hello", 5) == 5);
        SDL_assert(SDL_CloseIO(io));

        size_t size;
        char *text = (char *)SDL_PhysFS_LoadFile("pref/stream.txt", &size);
        SDL_assert(text != NULL && size == 5 && memcmp(text, "Hello", 5) == 0);
        SDL_free(text);

        // Appending keeps what was there.
        io = SDL_PhysFS_IOFromFile("stream.txt", "ab");
        SDL_assert(io != NULL);
        SDL_assert(SDL_IOprintf(io, ", %s!", "World") == 8);
        SDL_assert(SDL_CloseIO(io));
        text = (char *)SDL_PhysFS_LoadFile("pref/stream.txt", &size);
        SDL_assert(text != NULL && size == 13 && memcmp(text, "Hello, World!", 13) == 0);
        SDL_free(text);

        // Reading it back through a stream, where a NULL mode reads too.
        io = SDL_PhysFS_IOFromFile("pref/stream.txt", NULL);
        SDL_assert(io != NULL);
        SDL_assert(SDL_GetIOSize(io) == 13);
        SDL_assert(SDL_CloseIO(io));
        io = SDL_PhysFS_IOFromFile("pref/stream.txt", "rb");
        SDL_assert(io != NULL);
        SDL_assert(SDL_GetIOSize(io) == 13);
        char buffer[16];
        SDL_assert(SDL_ReadIO(io, buffer, 5) == 5);
        SDL_assert(memcmp(buffer, "Hello", 5) == 0);

        // A stream opened for reading cannot be written to.
        SDL_assert(SDL_WriteIO(io, "x", 1) == 0);
        SDL_assert(SDL_CloseIO(io));

        // A stream opened for writing cannot be read from.
        io = SDL_PhysFS_IOFromFile("stream.txt", "wb");
        SDL_assert(io != NULL);
        SDL_assert(SDL_ReadIO(io, buffer, 1) == 0);
        SDL_assert(SDL_CloseIO(io));

        // Writing replaces the file, leaving it empty here.
        SDL_PathInfo info;
        SDL_assert(SDL_PhysFS_GetPathInfo("pref/stream.txt", &info));
        SDL_assert(info.size == 0);

        // Appending creates a file that does not exist yet.
        io = SDL_PhysFS_IOFromFile("appended.txt", "a");
        SDL_assert(io != NULL);
        SDL_assert(SDL_WriteIO(io, "new", 3) == 3);
        SDL_assert(SDL_CloseIO(io));
        SDL_assert(SDL_PhysFS_GetPathInfo("pref/appended.txt", &info));
        SDL_assert(info.size == 3);

        // PhysFS cannot read and write the same file at once.
        SDL_assert(SDL_PhysFS_IOFromFile("stream.txt", "r+") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "reading and writing at once") != NULL);
        SDL_assert(SDL_PhysFS_IOFromFile("stream.txt", "w+b") == NULL);
        SDL_assert(SDL_PhysFS_IOFromFile("stream.txt", "a+") == NULL);

        // Invalid arguments are rejected.
        SDL_assert(SDL_PhysFS_IOFromFile("stream.txt", "x") == NULL);
        SDL_assert(SDL_PhysFS_IOFromFile("stream.txt", "rt") == NULL);
        SDL_assert(SDL_PhysFS_IOFromFile("stream.txt", "") == NULL);
        SDL_assert(SDL_PhysFS_IOFromFile(NULL, "r") == NULL);
        SDL_assert(SDL_PhysFS_IOFromFile(NULL, NULL) == NULL);

        // Each mode reports what it failed to do.
        SDL_assert(SDL_PhysFS_IOFromFile("res/notfound.txt", "r") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to open file for reading") != NULL);
        SDL_assert(SDL_PhysFS_IOFromFile("missingdir/file.txt", "w") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to open file for writing") != NULL);
        SDL_assert(SDL_PhysFS_IOFromFile("missingdir/file.txt", "a") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to open file for appending") != NULL);

        SDL_assert(SDL_PhysFS_RemovePath("stream.txt"));
        SDL_assert(SDL_PhysFS_RemovePath("appended.txt"));
    }

    // SDL_PhysFS_ExtractDirectory, from a tree built in the write directory
    // to a directory on the real file system.
    {
        SDL_assert(SDL_PhysFS_CreateDirectory("extract/sub/deep"));
        SDL_assert(SDL_PhysFS_SaveFile("extract/a.txt", "alpha", 5));
        SDL_assert(SDL_PhysFS_SaveFile("extract/sub/b.txt", "beta", 4));
        SDL_assert(SDL_PhysFS_SaveFile("extract/sub/deep/empty.txt", NULL, 0));
        SDL_assert(SDL_PhysFS_CreateDirectory("extract/emptydir"));

        // Bigger than one chunk of the copy, to make sure every chunk lands.
        const size_t bigSize = 20000;
        char *big = (char *)SDL_malloc(bigSize);
        SDL_assert(big != NULL);
        for (size_t i = 0; i < bigSize; i++) {
            big[i] = (char)('a' + (i % 26));
        }
        SDL_assert(SDL_PhysFS_SaveFile("extract/sub/big.bin", big, bigSize));

        char *dest = NULL;
        SDL_assert(SDL_asprintf(&dest, "%s/extracted/nested", writeRoot) > 0);
        SDL_assert(SDL_PhysFS_ExtractDirectory("pref/extract", dest));

        char *path = NULL;
        size_t size = 0;
        SDL_PathInfo info;

        SDL_assert(SDL_asprintf(&path, "%s/a.txt", dest) > 0);
        char *data = (char *)SDL_LoadFile(path, &size);
        SDL_assert(data != NULL && size == 5 && memcmp(data, "alpha", 5) == 0);
        SDL_free(data);
        SDL_free(path);

        SDL_assert(SDL_asprintf(&path, "%s/sub/b.txt", dest) > 0);
        data = (char *)SDL_LoadFile(path, &size);
        SDL_assert(data != NULL && size == 4 && memcmp(data, "beta", 4) == 0);
        SDL_free(data);
        SDL_free(path);

        SDL_assert(SDL_asprintf(&path, "%s/sub/big.bin", dest) > 0);
        data = (char *)SDL_LoadFile(path, &size);
        SDL_assert(data != NULL && size == bigSize && memcmp(data, big, bigSize) == 0);
        SDL_free(data);
        SDL_free(path);

        SDL_assert(SDL_asprintf(&path, "%s/sub/deep/empty.txt", dest) > 0);
        SDL_assert(SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE && info.size == 0);
        SDL_free(path);

        SDL_assert(SDL_asprintf(&path, "%s/emptydir", dest) > 0);
        SDL_assert(SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_DIRECTORY);
        SDL_free(path);

        // Extracting again overwrites what is already there, and a trailing
        // slash on either path makes no difference.
        SDL_assert(SDL_PhysFS_SaveFile("extract/a.txt", "omega", 5));
        SDL_assert(SDL_asprintf(&path, "%s/", dest) > 0);
        SDL_assert(SDL_PhysFS_ExtractDirectory("pref/extract/", path));
        SDL_free(path);
        SDL_assert(SDL_asprintf(&path, "%s/a.txt", dest) > 0);
        data = (char *)SDL_LoadFile(path, &size);
        SDL_assert(data != NULL && size == 5 && memcmp(data, "omega", 5) == 0);
        SDL_free(data);
        SDL_free(path);

        // The contents of an archive extract the same way.
        char *zipDest = NULL;
        SDL_assert(SDL_asprintf(&zipDest, "%s/extracted/zip", writeRoot) > 0);
        SDL_assert(SDL_PhysFS_Mount("resources/test.zip", "extractzip", true));
        SDL_assert(SDL_PhysFS_ExtractDirectory("extractzip", zipDest));
        SDL_assert(SDL_PhysFS_Unmount("resources/test.zip"));
        SDL_assert(SDL_asprintf(&path, "%s/test.txt", zipDest) > 0);
        data = (char *)SDL_LoadFile(path, &size);
        SDL_assert(data != NULL && size == 13 && memcmp(data, "Hello, World!", 13) == 0);
        SDL_free(data);
        SDL_assert(SDL_RemovePath(path));
        SDL_free(path);
        SDL_assert(SDL_RemovePath(zipDest));
        SDL_free(zipDest);

        // Only directories can be extracted.
        SDL_assert(SDL_PhysFS_ExtractDirectory("pref/extract/a.txt", dest) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "is not a directory") != NULL);
        SDL_assert(SDL_PhysFS_ExtractDirectory("pref/notfound", dest) == false);
        SDL_assert(SDL_PhysFS_ExtractDirectory(NULL, dest) == false);
        SDL_assert(SDL_PhysFS_ExtractDirectory("pref/extract", NULL) == false);
        SDL_assert(SDL_PhysFS_ExtractDirectory("pref/extract", "") == false);

        // Clean up both trees.
        const char *entries[] = {
            "sub/deep/empty.txt", "sub/deep", "sub/big.bin", "sub/b.txt", "sub",
            "emptydir", "a.txt"
        };
        for (size_t i = 0; i < SDL_arraysize(entries); i++) {
            SDL_assert(SDL_asprintf(&path, "%s/%s", dest, entries[i]) > 0);
            SDL_assert(SDL_RemovePath(path));
            SDL_free(path);
            SDL_assert(SDL_asprintf(&path, "extract/%s", entries[i]) > 0);
            SDL_assert(SDL_PhysFS_RemovePath(path));
            SDL_free(path);
        }
        SDL_assert(SDL_RemovePath(dest));
        SDL_assert(SDL_asprintf(&path, "%s/extracted", writeRoot) > 0);
        SDL_assert(SDL_RemovePath(path));
        SDL_free(path);
        SDL_assert(SDL_PhysFS_RemovePath("extract"));
        SDL_free(dest);
        SDL_free(big);
    }

    // SDL_PhysFS_OpenStorage
    {
        SDL_Storage *storage = SDL_PhysFS_OpenStorage();
        SDL_assert(storage != NULL);
        SDL_assert(SDL_StorageReady(storage));

        // Reading goes through the search path.
        Uint64 size = 0;
        SDL_assert(SDL_GetStorageFileSize(storage, "res/test.txt", &size));
        SDL_assert(size == 13);
        char text[13];
        SDL_assert(SDL_ReadStorageFile(storage, "res/test.txt", text, sizeof(text)));
        SDL_assert(memcmp(text, "Hello, World!", 13) == 0);

        // The length has to match the file exactly.
        SDL_assert(SDL_ReadStorageFile(storage, "res/test.txt", text, 5) == false);
        SDL_assert(SDL_ReadStorageFile(storage, "res/notfound.txt", text, 5) == false);

        // Archives are read the same way.
        SDL_assert(SDL_PhysFS_Mount("resources/test.zip", "storagezip", true));
        SDL_assert(SDL_GetStorageFileSize(storage, "storagezip/test.txt", &size));
        SDL_assert(size == 13);
        SDL_assert(SDL_ReadStorageFile(storage, "storagezip/test.txt", text, sizeof(text)));
        SDL_assert(memcmp(text, "Hello, World!", 13) == 0);
        SDL_assert(SDL_PhysFS_Unmount("resources/test.zip"));

        // Path information.
        SDL_PathInfo info;
        SDL_assert(SDL_GetStoragePathInfo(storage, "res", &info));
        SDL_assert(info.type == SDL_PATHTYPE_DIRECTORY);
        SDL_assert(SDL_GetStoragePathInfo(storage, "res/notfound.txt", &info) == false);

        // Enumerating and globbing.
        int count = 0;
        SDL_assert(SDL_EnumerateStorageDirectory(storage, "res", enumerateCounter, &count));
        SDL_assert(count >= 4);
        char **files = SDL_GlobStorageDirectory(storage, "res", "*.zip", 0, &count);
        SDL_assert(files != NULL);
        SDL_assert(count == 1);
        SDL_assert(SDL_strcmp(files[0], "test.zip") == 0);
        SDL_free(files);

        // Writing goes to the write directory, which is mounted at pref.
        SDL_assert(SDL_CreateStorageDirectory(storage, "storage"));
        SDL_assert(SDL_WriteStorageFile(storage, "storage/file.txt", "storage", 7));
        SDL_assert(SDL_GetStorageFileSize(storage, "pref/storage/file.txt", &size));
        SDL_assert(size == 7);

        // An empty write succeeds, and leaves an empty file.
        SDL_assert(SDL_WriteStorageFile(storage, "storage/empty.txt", NULL, 0));
        SDL_assert(SDL_GetStorageFileSize(storage, "pref/storage/empty.txt", &size));
        SDL_assert(size == 0);

        // Copying reads from the search path, and writes to the write directory.
        SDL_assert(SDL_CopyStorageFile(storage, "res/test.txt", "storage/copy.txt"));
        SDL_assert(SDL_ReadStorageFile(storage, "pref/storage/copy.txt", text, sizeof(text)));
        SDL_assert(memcmp(text, "Hello, World!", 13) == 0);
        SDL_assert(SDL_CopyStorageFile(storage, "res/notfound.txt", "storage/missing.txt") == false);

        // PhysFS cannot rename paths or report free space.
        SDL_assert(SDL_RenameStoragePath(storage, "storage/copy.txt", "storage/renamed.txt") == false);
        SDL_assert(SDL_GetStorageSpaceRemaining(storage) == 0);

        // Removing goes to the write directory too.
        SDL_assert(SDL_RemoveStoragePath(storage, "storage/copy.txt"));
        SDL_assert(SDL_RemoveStoragePath(storage, "storage/empty.txt"));
        SDL_assert(SDL_RemoveStoragePath(storage, "storage/file.txt"));
        SDL_assert(SDL_RemoveStoragePath(storage, "storage"));
        SDL_assert(SDL_GetStoragePathInfo(storage, "pref/storage", NULL) == false);

        SDL_assert(SDL_CloseStorage(storage));
    }

    // SDL_PhysFS_Mount, SDL_PhysFS_GetRealDirectory, SDL_PhysFS_GetMountPoint and
    // SDL_PhysFS_GetSearchPath. Both resources and test.zip have a test.txt,
    // so mounting both at the same point shows which one wins.
    {
        // resources is already mounted at res, by SDL_PhysFS_Mount().
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetMountPoint("resources"), "res/") == 0);
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetRealDirectory("res/test.txt"), "resources") == 0);

        // Appending leaves the file with the mount that was there first.
        SDL_assert(SDL_PhysFS_Mount("resources/test.zip", "res", true));
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetRealDirectory("res/test.txt"), "resources") == 0);

        int searchCount = 0;
        char **searchPath = SDL_PhysFS_GetSearchPath(&searchCount);
        SDL_assert(searchPath != NULL);
        SDL_assert(searchCount >= 2);
        SDL_assert(searchPath[searchCount] == NULL);
        int resources = -1;
        int zip = -1;
        for (int i = 0; searchPath[i] != NULL; i++) {
            if (SDL_strcmp(searchPath[i], "resources") == 0) {
                resources = i;
            }
            else if (SDL_strcmp(searchPath[i], "resources/test.zip") == 0) {
                zip = i;
            }
        }
        SDL_assert(resources >= 0 && zip > resources);
        SDL_free(searchPath);
        SDL_assert(SDL_PhysFS_Unmount("resources/test.zip"));

        // Prepending puts it ahead, so the file comes from the archive instead.
        SDL_assert(SDL_PhysFS_Mount("resources/test.zip", "res", false));
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetRealDirectory("res/test.txt"), "resources/test.zip") == 0);
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetMountPoint("resources/test.zip"), "res/") == 0);

        searchPath = SDL_PhysFS_GetSearchPath(NULL);
        SDL_assert(searchPath != NULL);
        SDL_assert(SDL_strcmp(searchPath[0], "resources/test.zip") == 0);
        SDL_free(searchPath);

        // Files only one mount has still come from that mount.
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetRealDirectory("res/test.bmp"), "resources") == 0);

        // Mounting it again fails, rather than silently succeeding, and leaves
        // the existing mount where it was.
        SDL_assert(SDL_PhysFS_Mount("resources/test.zip", "elsewhere", true) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "is already mounted") != NULL);
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetMountPoint("resources/test.zip"), "res/") == 0);
        SDL_assert(SDL_PhysFS_GetPathInfo("elsewhere", NULL) == false);
        SDL_assert(SDL_PhysFS_Unmount("resources/test.zip"));
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetRealDirectory("res/test.txt"), "resources") == 0);

        // The root is reported as "/".
        SDL_assert(SDL_PhysFS_Mount("resources/test.zip", NULL, true));
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetMountPoint("resources/test.zip"), "/") == 0);
        SDL_assert(SDL_strcmp(SDL_PhysFS_GetRealDirectory("test.txt"), "resources/test.zip") == 0);
        SDL_assert(SDL_PhysFS_Unmount("resources/test.zip"));

        // Things that are not there report why.
        SDL_assert(SDL_PhysFS_GetRealDirectory("res/notfound.txt") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "was not found in the search path") != NULL);
        SDL_assert(SDL_PhysFS_GetMountPoint("notmounted") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to find mount point") != NULL);
        SDL_assert(SDL_PhysFS_GetRealDirectory(NULL) == NULL);
        SDL_assert(SDL_PhysFS_GetMountPoint(NULL) == NULL);
    }

    // SDL_PhysFS_GetArchiveTypes and SDL_PhysFS_IsArchive
    {
        int count = -1;
        char **types = SDL_PhysFS_GetArchiveTypes(&count);
        SDL_assert(types != NULL);
        SDL_assert(count > 0);
        SDL_assert(types[count] == NULL);

        // Extensions are lowercase, without a leading ".".
        SDL_assert(listContains(types, "zip"));
        for (int i = 0; i < count; i++) {
            SDL_assert(types[i][0] != '.');
            for (const char *c = types[i]; *c != '\0'; c++) {
                SDL_assert(*c == SDL_tolower((unsigned char)*c));
            }
        }
        SDL_free(types);

        // count may be NULL.
        types = SDL_PhysFS_GetArchiveTypes(NULL);
        SDL_assert(types != NULL);
        SDL_free(types);

        // Only the file's own extension counts, regardless of case.
        SDL_assert(SDL_PhysFS_IsArchive("test.zip"));
        SDL_assert(SDL_PhysFS_IsArchive("Game.ZIP"));
        SDL_assert(SDL_PhysFS_IsArchive("resources/test.zip"));
        SDL_assert(SDL_PhysFS_IsArchive("C:\\games\\game.Zip"));
        SDL_assert(SDL_PhysFS_IsArchive("test.txt") == false);
        SDL_assert(SDL_PhysFS_IsArchive("zip") == false);
        SDL_assert(SDL_PhysFS_IsArchive("test.zip.txt") == false);
        SDL_assert(SDL_PhysFS_IsArchive("archive.zip/readme") == false);
        SDL_assert(SDL_PhysFS_IsArchive("test.") == false);
        SDL_assert(SDL_PhysFS_IsArchive("") == false);
        SDL_assert(SDL_PhysFS_IsArchive(NULL) == false);

        // Every reported type is one IsArchive() accepts.
        types = SDL_PhysFS_GetArchiveTypes(&count);
        SDL_assert(types != NULL);
        for (int i = 0; i < count; i++) {
            char *name = NULL;
            SDL_assert(SDL_asprintf(&name, "file.%s", types[i]) > 0);
            SDL_assert(SDL_PhysFS_IsArchive(name));
            SDL_free(name);
        }
        SDL_free(types);
    }

    // SDL_PhysFS_IOStatus
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_OK) == SDL_IO_STATUS_READY);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_PAST_EOF) == SDL_IO_STATUS_EOF);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_OUT_OF_MEMORY) == SDL_IO_STATUS_ERROR);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_UNSUPPORTED) == SDL_IO_STATUS_ERROR);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_NOT_INITIALIZED) == SDL_IO_STATUS_ERROR);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_OPEN_FOR_READING) == SDL_IO_STATUS_READONLY);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_READ_ONLY) == SDL_IO_STATUS_READONLY);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_OPEN_FOR_WRITING) == SDL_IO_STATUS_WRITEONLY);
    SDL_assert(SDL_PhysFS_IOStatus(-1) == SDL_IO_STATUS_ERROR);
    SDL_assert(SDL_PhysFS_IOStatus(PHYSFS_ERR_IO) == SDL_IO_STATUS_ERROR);

    // SDL_PhysFS_SetError appends the PhysFS error, and clears it.
    {
        PHYSFS_setErrorCode(PHYSFS_ERR_NOT_FOUND);
        SDL_assert(SDL_PhysFS_SetError("Failed to load %s %d", "level", 1) == false);
        SDL_assert(SDL_strcmp(SDL_GetError(), "Failed to load level 1 (not found)") == 0);
        SDL_assert(PHYSFS_getLastErrorCode() == PHYSFS_ERR_OK);

        // With no PhysFS error, the message is left as it is.
        SDL_assert(SDL_PhysFS_SetError("Nothing from PhysFS") == false);
        SDL_assert(SDL_strcmp(SDL_GetError(), "Nothing from PhysFS") == 0);

        // A PhysFS failure inside SDL_PhysFS reports what failed, and why.
        SDL_assert(SDL_PhysFS_Mount("notfound.zip", "notfound", true) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "SDL_physfs.h") == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to mount (") != NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "(no error)") == NULL);
    }

    // SDL_PhysFS_IOFromFile closes the PhysFS handle when the stream cannot
    // be created, rather than leaving it open.
    {
        SDL_malloc_func mallocFunc;
        SDL_realloc_func reallocFunc;
        SDL_free_func freeFunc;
        SDL_GetMemoryFunctions(&mallocFunc, &originalCalloc, &reallocFunc, &freeFunc);
        SDL_assert(SDL_SetMemoryFunctions(mallocFunc, failingCalloc, reallocFunc, freeFunc));

        // PhysFS may open the file through SDL as well, so count the calls a
        // successful open makes, and fail only the last one, which is the
        // stream SDL_PhysFS_IOFromHandle() creates.
        callocCount = 0;
        SDL_IOStream *io = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        SDL_assert(io != NULL);
        SDL_assert(SDL_CloseIO(io));
        SDL_assert(callocCount > 0);

        failCallocAt = callocCount;
        callocCount = 0;
        io = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        failCallocAt = 0;
        SDL_assert(SDL_SetMemoryFunctions(mallocFunc, originalCalloc, reallocFunc, freeFunc));
        SDL_assert(io == NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to open file") == NULL);

        // PhysFS refuses to unmount an archive with files still open in it, so
        // this fails if the handle was leaked.
        SDL_assert(SDL_PhysFS_Unmount("resources"));
        SDL_assert(SDL_PhysFS_Mount("resources", "res", true));
    }

    // SDL_PhysFS_Unmount
    SDL_assert(SDL_PhysFS_Unmount("resources") == true);

    // Clean up the files written above.
    SDL_assert(SDL_PhysFS_RemovePath("test.txt"));
    SDL_assert(SDL_PhysFS_RemovePath("empty.txt"));

    // SDL_PhysFS_Quit
    SDL_assert(SDL_PhysFS_Quit() == true);

    // Streams still open at SDL_PhysFS_Quit() have their files closed: they
    // fail from then on, rather than reading freed memory, and still close.
    {
        SDL_assert(SDL_PhysFS_Init(argv[0]));
        SDL_assert(SDL_PhysFS_Mount("resources", "res", true));
        SDL_assert(SDL_PhysFS_SetWriteDirectory(writeRoot));

        SDL_IOStream *reader = SDL_PhysFS_IOFromFile("res/test.txt", NULL);
        SDL_IOStream *writer = SDL_PhysFS_IOFromFile("quit.txt", "w");
        SDL_assert(reader != NULL && writer != NULL);
        SDL_assert(SDL_WriteIO(writer, "saved", 5) == 5);

        SDL_assert(SDL_PhysFS_Quit());
        SDL_assert(SDL_PhysFS_WasInit() == false);

        char buffer[8];
        SDL_ClearError();
        SDL_assert(SDL_ReadIO(reader, buffer, sizeof(buffer)) == 0);
        SDL_assert(SDL_GetIOStatus(reader) == SDL_IO_STATUS_ERROR);
        SDL_assert(SDL_strstr(SDL_GetError(), "PhysFS shut down") != NULL);
        SDL_assert(SDL_WriteIO(writer, "more", 4) == 0);
        SDL_assert(SDL_CloseIO(reader));
        SDL_assert(SDL_CloseIO(writer));

        // Closing the write stream's file flushed what was written.
        char *path = NULL;
        SDL_assert(SDL_asprintf(&path, "%s/quit.txt", writeRoot) > 0);
        size_t size = 0;
        char *data = (char *)SDL_LoadFile(path, &size);
        SDL_assert(data != NULL && size == 5 && SDL_memcmp(data, "saved", 5) == 0);
        SDL_free(data);
        SDL_assert(SDL_RemovePath(path));
        SDL_free(path);
    }

    // Failures to write, flush and close files are reported, using a write
    // directory whose files fail on demand.
    {
        SDL_assert(SDL_PhysFS_Init(argv[0]));
        SDL_assert(PHYSFS_registerArchiver(&failingArchiver));

        // PhysFS only hands a path that is not a directory to an archiver, so
        // the write directory has to be a file.
        char *writeDir = NULL;
        SDL_assert(SDL_asprintf(&writeDir, "%s/writedir." FAILING_EXTENSION, writeRoot) > 0);
        SDL_IOStream *file = SDL_IOFromFile(writeDir, "wb");
        SDL_assert(file != NULL);
        SDL_assert(SDL_CloseIO(file));
        SDL_assert(SDL_PhysFS_SetWriteDirectory(writeDir));

        // Writing works while nothing fails.
        SDL_assert(SDL_PhysFS_SaveFile("ok.txt", "data", 4));

        // A failed write is a failed SDL_PhysFS_SaveFile().
        failingWrite = true;
        SDL_assert(SDL_PhysFS_SaveFile("write.txt", "data", 4) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to write data to file") != NULL);
        failingWrite = false;

        // A short write is a failed SDL_PhysFS_SaveFile() as well, rather
        // than a partial success.
        failingShortWrite = true;
        SDL_assert(SDL_PhysFS_SaveFile("short.txt", "data", 4) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to write data to file") != NULL);
        failingShortWrite = false;

        // A failed close is a failed SDL_PhysFS_SaveFile() too, as the data
        // may never have reached the file.
        failingFlush = true;
        SDL_assert(SDL_PhysFS_SaveFile("close.txt", "data", 4) == false);
        SDL_assert(SDL_strstr(SDL_GetError(), "Failed to close file") != NULL);
        SDL_assert(SDL_strstr(SDL_GetError(), PHYSFS_getErrorByCode(PHYSFS_ERR_IO)) != NULL);

        // SDL_CloseIO() reports a failed close.
        {
            PHYSFS_File *handle = PHYSFS_openWrite("stream.txt");
            SDL_assert(handle != NULL);
            SDL_IOStream *io = SDL_PhysFS_IOFromHandle(handle);
            SDL_assert(io != NULL);
            SDL_assert(SDL_WriteIO(io, "data", 4) == 4);
            SDL_assert(SDL_CloseIO(io) == false);
            SDL_assert(SDL_strstr(SDL_GetError(), "Failed to close file") != NULL);
            SDL_assert(SDL_strstr(SDL_GetError(), PHYSFS_getErrorByCode(PHYSFS_ERR_IO)) != NULL);
        }
        failingFlush = false;

        // SDL_CloseIO() reports a failed flush of buffered data.
        {
            PHYSFS_File *handle = PHYSFS_openWrite("buffered.txt");
            SDL_assert(handle != NULL);
            SDL_assert(PHYSFS_setBuffer(handle, 64));
            SDL_IOStream *io = SDL_PhysFS_IOFromHandle(handle);
            SDL_assert(io != NULL);
            SDL_assert(SDL_WriteIO(io, "data", 4) == 4);
            failingWrite = true;
            SDL_assert(SDL_CloseIO(io) == false);
            SDL_assert(SDL_strstr(SDL_GetError(), "Failed to flush file") != NULL);
            SDL_assert(SDL_strstr(SDL_GetError(), PHYSFS_getErrorByCode(PHYSFS_ERR_IO)) != NULL);
            failingWrite = false;
        }

        // The handles that failed to close stay open in PhysFS, so it cannot
        // quit while they still fail to flush...
        failingFlush = true;
        SDL_assert(SDL_PhysFS_Quit() == false);

        // ...and closes them once they can be.
        failingFlush = false;
        SDL_assert(SDL_PhysFS_Quit() == true);

        SDL_assert(SDL_RemovePath(writeDir));
        SDL_free(writeDir);
    }

    SDL_Quit();

    return 0;
}
