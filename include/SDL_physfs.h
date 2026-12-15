/**
 * SDL_physfs.h v4.0.0 - PhysFS virtual file system support for SDL.
 *
 * https://github.com/RobLoach/SDL_PhysFS
 *
 * @license zlib
 *
 * Copyright (c) 2026 Rob Loach <https://robloach.net>
 *
 * This software is provided 'as-is', without any express or implied
 * warranty.  In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 */
#ifndef SDL_PHYSFS_H__
#define SDL_PHYSFS_H__

#include <SDL3/SDL.h>

#ifndef SDL_PHYSFS_DEF
#ifdef SDL_PHYSFS_STATIC
#define SDL_PHYSFS_DEF static
#else
#define SDL_PHYSFS_DEF extern
#endif
#endif

#define SDL_PHYSFS_MAJOR_VERSION 4
#define SDL_PHYSFS_MINOR_VERSION 0
#define SDL_PHYSFS_MICRO_VERSION 0
#define SDL_PHYSFS_VERSION SDL_VERSIONNUM(SDL_PHYSFS_MAJOR_VERSION, SDL_PHYSFS_MINOR_VERSION, SDL_PHYSFS_MICRO_VERSION)
#define SDL_PHYSFS_VERSION_ATLEAST(X, Y, Z) (SDL_PHYSFS_VERSION >= SDL_VERSIONNUM(X, Y, Z))

#ifdef __cplusplus
extern "C" {
#endif

SDL_PHYSFS_DEF int SDLCALL SDL_PhysFS_GetVersion(void);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_Init(const char *argv0);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_Quit(void);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_WasInit(void);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_MountPrefPath(const char *org, const char *app, const char *mountpoint);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_Mount(const char *newdir, const char *mountpoint, bool append);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_MountFromMem(const void *mem, size_t size, const char *newdir, const char *mountpoint, bool free_on_unmount);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_Mount_IO(SDL_IOStream *src, const char *newdir, const char *mountpoint, bool closeio);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_Unmount(const char *olddir);
SDL_PHYSFS_DEF const char * SDLCALL SDL_PhysFS_GetMountPoint(const char *dir);
SDL_PHYSFS_DEF const char * SDLCALL SDL_PhysFS_GetRealDirectory(const char *file);
SDL_PHYSFS_DEF char ** SDLCALL SDL_PhysFS_GetSearchPath(int *count);
SDL_PHYSFS_DEF char ** SDLCALL SDL_PhysFS_GetArchiveTypes(int *count);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_IsArchive(const char *file);
SDL_PHYSFS_DEF SDL_IOStream * SDLCALL SDL_PhysFS_IOFromFile(const char *file, const char *mode);
SDL_PHYSFS_DEF SDL_Surface * SDLCALL SDL_PhysFS_LoadBMP(const char *file);
SDL_PHYSFS_DEF SDL_Surface * SDLCALL SDL_PhysFS_LoadJPG(const char *file);
SDL_PHYSFS_DEF SDL_Surface * SDLCALL SDL_PhysFS_LoadPNG(const char *file);
SDL_PHYSFS_DEF SDL_Surface * SDLCALL SDL_PhysFS_LoadSurface(const char *file);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_LoadWAV(const char *path, SDL_AudioSpec *spec, Uint8 **audio_buf, Uint32 *audio_len);
SDL_PHYSFS_DEF void * SDLCALL SDL_PhysFS_LoadFile(const char *file, size_t *datasize);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_SaveFile(const char *file, const void *data, size_t datasize);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_SetWriteDirectory(const char *path);
SDL_PHYSFS_DEF const char * SDLCALL SDL_PhysFS_GetWriteDirectory(void);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_CreateDirectory(const char *path);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_RemovePath(const char *path);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_GetPathInfo(const char *path, SDL_PathInfo *info);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_EnumerateDirectory(const char *path, SDL_EnumerateDirectoryCallback callback, void *userdata);
SDL_PHYSFS_DEF char ** SDLCALL SDL_PhysFS_GlobDirectory(const char *path, const char *pattern, SDL_GlobFlags flags, int *count);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_ExtractDirectory(const char *path, const char *dest);
SDL_PHYSFS_DEF SDL_Storage * SDLCALL SDL_PhysFS_OpenStorage(void);
SDL_PHYSFS_DEF bool SDLCALL SDL_PhysFS_SetError(SDL_PRINTF_FORMAT_STRING const char *fmt, ...) SDL_PRINTF_VARARG_FUNC(1);

#ifdef _INCLUDE_PHYSFS_H_
SDL_PHYSFS_DEF SDL_IOStream * SDLCALL SDL_PhysFS_IOFromHandle(PHYSFS_File *handle);
#endif

#ifndef SDL_PhysFS_IMG_Load
/**
 * Load an image through PhysFS with SDL_image.
 *
 * @param file The file to load from PhysFS.
 *
 * @returns The SDL_Surface*, or NULL on failure. Use SDL_GetError() to get more information.
 */
#define SDL_PhysFS_IMG_Load(file) (IMG_Load_IO(SDL_PhysFS_IOFromFile(file, NULL), true))
#endif  // SDL_PhysFS_IMG_Load

#ifndef SDL_PhysFS_STBIMG_Load
/**
 * Integration with SDL_stbimage.h for image loading support with stb_image.h.
 *
 * Be sure to include both SDL_physfs.h and SDL_stbimage.h for this to function properly.
 *
 * @param file The file to load from PhysFS.
 *
 * @returns The SDL_Surface*, or NULL on failure. Use SDL_GetError() to get more information.
 *
 * @sa https://github.com/DanielGibson/Snippets/blob/master/SDL_stbimage.h
 */
#define SDL_PhysFS_STBIMG_Load(file) (STBIMG_Load_IO(SDL_PhysFS_IOFromFile(file, NULL), true))
#endif  // SDL_PhysFS_STBIMG_Load

#ifndef SDL_PhysFS_MIX_LoadAudio
/**
 * Load a supported audio format with SDL3_mixer through PhysFS.
 *
 * @param mixer The MIX_Mixer* the audio will be played on, or NULL.
 * @param file The file to load from PhysFS.
 * @param predecode A bool; true to decode the whole file into memory up front.
 *
 * @returns The MIX_Audio*, or NULL on failure. Use SDL_GetError() to get more information.
 *
 * @sa https://wiki.libsdl.org/SDL3_mixer/MIX_LoadAudio_IO
 */
#define SDL_PhysFS_MIX_LoadAudio(mixer, file, predecode) (MIX_LoadAudio_IO(mixer, SDL_PhysFS_IOFromFile(file, NULL), predecode, true))
#endif  // SDL_PhysFS_MIX_LoadAudio

#ifndef SDL_PhysFS_TTF_OpenFont
/**
 * Load a font with SDL_ttf from PhysFS, at the given size.
 *
 * @param file The file to load from PhysFS.
 * @param ptsize A float point size to use for the newly-opened font.
 *
 * @returns The TTF_Font*, or NULL on failure. Use SDL_GetError() to get more information.
 *
 * @sa https://wiki.libsdl.org/SDL3_ttf/TTF_OpenFontIO
 */
#define SDL_PhysFS_TTF_OpenFont(file, ptsize) (TTF_OpenFontIO(SDL_PhysFS_IOFromFile(file, NULL), true, ptsize))
#endif  // SDL_PhysFS_TTF_OpenFont

#ifndef SDL_PhysFS_LoadSVG
/**
 * Load an SVG file from PhysFS into an SDL_Surface.
 *
 * Requires SDL 3.6.0 or newer.
 *
 * @param file The file to load from PhysFS.
 *
 * @returns The SDL_Surface*, or NULL on failure. Use SDL_GetError() to get more information.
 */
#if SDL_VERSION_ATLEAST(3, 6, 0)
#define SDL_PhysFS_LoadSVG(file) (SDL_LoadSVG_IO(SDL_PhysFS_IOFromFile(file, NULL), true))
#else
#define SDL_PhysFS_LoadSVG(file) ((void)(file), SDL_SetError("SDL_PhysFS_LoadSVG requires SDL 3.6.0 or newer"), (SDL_Surface *)NULL)
#endif
#endif  // SDL_PhysFS_LoadSVG

#ifndef SDL_PhysFS_AddGamepadMappingsFromFile
/**
 * Load a set of gamepad mappings from a file in PhysFS.
 *
 * @param file The file to load from PhysFS.
 *
 * @returns Returns the number of mappings added or -1 on failure; call SDL_GetError() for more information.
 *
 * @sa https://wiki.libsdl.org/SDL3/SDL_AddGamepadMappingsFromFile
 */
#define SDL_PhysFS_AddGamepadMappingsFromFile(file) (SDL_AddGamepadMappingsFromIO(SDL_PhysFS_IOFromFile(file, NULL), true))
#endif // SDL_PhysFS_AddGamepadMappingsFromFile

#ifdef __cplusplus
}
#endif

#endif  // SDL_PHYSFS_H__

#ifdef SDL_PHYSFS_IMPLEMENTATION
#ifndef SDL_PHYSFS_IMPLEMENTATION_ONCE
#define SDL_PHYSFS_IMPLEMENTATION_ONCE

#include <SDL3/SDL.h>

// physfs.h
#ifndef SDL_PHYSFS_PHYSFS_H
#define SDL_PHYSFS_PHYSFS_H "physfs.h"
#endif
#include SDL_PHYSFS_PHYSFS_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * PhysFS Allocator Callback to malloc().
 *
 * @internal
 */
static void *SDL_PhysFS_AllocatorMalloc(PHYSFS_uint64 size) {
    // On 32-bit platforms, a 64-bit size could wrap around to a small one.
    if (size > SDL_SIZE_MAX) {
        return NULL;
    }

    return SDL_malloc((size_t)size);
}

/**
 * PhysFS Allocator Callback to realloc().
 *
 * @internal
 */
static void *SDL_PhysFS_AllocatorRealloc(void *mem, PHYSFS_uint64 size) {
    // On 32-bit platforms, a 64-bit size could wrap around to a small one.
    if (size > SDL_SIZE_MAX) {
        return NULL;
    }

    return SDL_realloc(mem, (size_t)size);
}

/**
 * PhysFS Allocator Callback to free().
 *
 * @internal
 */
static void SDL_PhysFS_AllocatorFree(void *mem) {
    SDL_free(mem);
}

/**
 * An open SDL_PhysFS stream: the userdata of every SDL_IOStream from
 * SDL_PhysFS_IOFromHandle(), kept in a list so SDL_PhysFS_Quit() can close the
 * PhysFS files behind them.
 *
 * @internal
 */
typedef struct SDL_PhysFS_Stream {
    PHYSFS_File *file; /**< NULL once SDL_PhysFS_Quit() closed it. */
    struct SDL_PhysFS_Stream *prev;
    struct SDL_PhysFS_Stream *next;
} SDL_PhysFS_Stream;

/**
 * The open SDL_PhysFS streams whose files are still open.
 *
 * @internal
 */
static SDL_PhysFS_Stream *SDL_PhysFS_streams = NULL;

/**
 * Takes a stream out of the list of open ones.
 *
 * @internal
 */
static void SDL_PhysFS_UnlinkStream(SDL_PhysFS_Stream *stream) {
    if (stream->prev != NULL) {
        stream->prev->next = stream->next;
    }
    else if (SDL_PhysFS_streams == stream) {
        SDL_PhysFS_streams = stream->next;
    }
    if (stream->next != NULL) {
        stream->next->prev = stream->prev;
    }
    stream->prev = NULL;
    stream->next = NULL;
}

/**
 * Get the version of SDL_PhysFS that is linked against your program.
 *
 * @returns Returns the version of the linked library.
 */
int SDLCALL SDL_PhysFS_GetVersion(void) {
    return SDL_PHYSFS_VERSION;
}

/**
 * Initialize the PhysFS virtual file system.
 *
 * PhysFS is global, so this succeeds without doing anything when it is already
 * initialized, and the next SDL_PhysFS_Quit() shuts it down for everyone.
 *
 * @param argv0 The argv[0] string passed to your program's main, passed on to PHYSFS_init(). May be NULL on most platforms.
 *
 * @returns true on success, false otherwise.
 *
 * @sa SDL_PhysFS_Quit()
 */
bool SDLCALL SDL_PhysFS_Init(const char *argv0) {
    // Already running, such as from PHYSFS_init() directly: nothing to do.
    if (SDL_PhysFS_WasInit()) {
        return true;
    }

    // Set up the memory functions.
    PHYSFS_Allocator allocator;
    allocator.Init = NULL;
    allocator.Deinit = NULL;
    allocator.Malloc = &SDL_PhysFS_AllocatorMalloc;
    allocator.Realloc = &SDL_PhysFS_AllocatorRealloc;
    allocator.Free = &SDL_PhysFS_AllocatorFree;
    PHYSFS_setAllocator(&allocator);

    if (PHYSFS_init(argv0) == 0) {
        SDL_PhysFS_SetError("Failed to initialize PhysFS");
        PHYSFS_setAllocator(NULL);
        return false;
    }

    return true;
}

/**
 * Close the PhysFS virtual file system.
 *
 * Calling this when PhysFS is not initialized does nothing, and succeeds.
 *
 * SDL_IOStreams opened through SDL_PhysFS that are still open, such as ones
 * held by a TTF_Font or a streamed MIX_Audio, have their PhysFS files closed.
 * They fail to read or write from then on, and still have to be closed with
 * SDL_CloseIO().
 *
 * PhysFS cannot shut down while files are still open for writing and cannot be
 * flushed. This then fails, and PhysFS stays initialized, so it can be called
 * again once those files can be closed.
 *
 * @returns true on success, false otherwise.
 *
 * @sa SDL_PhysFS_Init()
 */
bool SDLCALL SDL_PhysFS_Quit(void) {
    // PhysFS would report it isn't initialized through its allocator, which is
    // not set up before the first PHYSFS_init(), so check first.
    if (!SDL_PhysFS_WasInit()) {
        return true;
    }

    // Close the files behind the streams that are still open, so the streams
    // don't point at what PHYSFS_deinit() frees. A file that fails its final
    // flush stays open, its stream with it, and so does PhysFS.
    for (SDL_PhysFS_Stream *stream = SDL_PhysFS_streams; stream != NULL;) {
        SDL_PhysFS_Stream *next = stream->next;
        if (PHYSFS_close(stream->file)) {
            stream->file = NULL;
            SDL_PhysFS_UnlinkStream(stream);
        }
        stream = next;
    }

    if (PHYSFS_deinit() == 0) {
        SDL_PhysFS_SetError("Failed to deinitialize PhysFS");
        return false;
    }

    // Remove the SDL allocator.
    PHYSFS_setAllocator(NULL);

    return true;
}

/**
 * Check whether PhysFS is initialized.
 *
 * PhysFS is global, so this is also true when it was initialized directly
 * with PHYSFS_init() rather than SDL_PhysFS_Init().
 *
 * @returns true if PhysFS is initialized, false otherwise.
 *
 * @sa SDL_PhysFS_Init()
 * @sa SDL_PhysFS_Quit()
 */
bool SDLCALL SDL_PhysFS_WasInit(void) {
    return PHYSFS_isInit() != 0;
}

/**
 * Converts a PHYSFS_ErrorCode into the matching SDL_IOStatus.
 *
 * SDL_IO_STATUS_NOT_READY is never returned, as SDL treats it as a non-blocking
 * stream asking to be tried again, which would retry a failed operation forever.
 *
 * @param error The PHYSFS_ErrorCode to convert.
 *
 * @returns SDL_IO_STATUS_READY for PHYSFS_ERR_OK, otherwise the SDL_IOStatus that best describes the error.
 *
 * @internal
 */
static SDL_IOStatus SDL_PhysFS_IOStatus(int error) {
    switch ((PHYSFS_ErrorCode)error) {
        case PHYSFS_ERR_OK: return SDL_IO_STATUS_READY;
        case PHYSFS_ERR_PAST_EOF: return SDL_IO_STATUS_EOF;
        case PHYSFS_ERR_OPEN_FOR_READING: return SDL_IO_STATUS_READONLY;
        case PHYSFS_ERR_READ_ONLY: return SDL_IO_STATUS_READONLY;
        case PHYSFS_ERR_OPEN_FOR_WRITING: return SDL_IO_STATUS_WRITEONLY;
        default: return SDL_IO_STATUS_ERROR;
    }
}

/**
 * Sets the SDL error message, with the latest PhysFS error appended to it.
 *
 * This turns a PhysFS failure into an SDL error, for code that calls PhysFS
 * directly, such as through SDL_PhysFS_IOFromHandle(). The PhysFS error is appended
 * in parentheses, and left out when PhysFS has none to report.
 *
 * ```c
 * PHYSFS_File *handle = PHYSFS_openRead("data.bin");
 * if (handle == NULL) {
 *     // SDL_GetError() is then "Failed to open data.bin (not found)".
 *     return SDL_PhysFS_SetError("Failed to open %s", "data.bin");
 * }
 * ```
 *
 * Reading the PhysFS error clears it, as PHYSFS_getLastErrorCode() does.
 *
 * @param fmt A printf()-style message format string.
 * @param ... Additional parameters matching % tokens in the fmt string, if any.
 *
 * @returns false, so it can be returned straight from a failing function.
 *
 * @sa https://wiki.libsdl.org/SDL3/SDL_SetError
 */
bool SDLCALL SDL_PhysFS_SetError(SDL_PRINTF_FORMAT_STRING const char *fmt, ...) {
    // Read the PhysFS error first, as it is cleared once it is read.
    const PHYSFS_ErrorCode err = PHYSFS_getLastErrorCode();

    if (fmt == NULL) {
        fmt = "";
    }

    char *message = NULL;
    va_list ap;
    va_start(ap, fmt);
    const int length = SDL_vasprintf(&message, fmt, ap);
    va_end(ap);
    if (length < 0) {
        return false;
    }

    if (err == PHYSFS_ERR_OK) {
        SDL_SetError("%s", message);
    }
    else {
        SDL_SetError("%s (%s)", message, PHYSFS_getErrorByCode(err));
    }

    SDL_free(message);
    return false;
}

/**
 * Mounts a directory or archive at the given mount point.
 *
 * Files are read from the first mount in the search path that has them, so
 * prepending a mod or patch archive layers its files over the ones that are
 * already mounted:
 *
 * ```c
 * SDL_PhysFS_Mount("base.zip", "data", true);
 * SDL_PhysFS_Mount("mod.zip", "data", false); // mod.zip wins over base.zip
 * ```
 *
 * Mounting a newdir that is already mounted fails, as it does with
 * SDL_PhysFS_MountFromMem() and SDL_PhysFS_Mount_IO(), since that mount may
 * not be the caller's to unmount. Unmount it first to move it.
 *
 * @param newdir Directory or archive to add to the path, in platform-dependent notation.
 * @param mountpoint Location in the interpolated tree that this archive will be "mounted", in platform-independent notation. NULL or "" is equivalent to "/".
 * @param append true to add it to the end of the search path, or false to add it to the front, ahead of everything already mounted.
 *
 * @returns true on success, false otherwise.
 *
 * @sa SDL_PhysFS_Unmount()
 * @sa SDL_PhysFS_GetRealDirectory()
 * @sa SDL_PhysFS_GetSearchPath()
 */
bool SDLCALL SDL_PhysFS_Mount(const char *newdir, const char *mountpoint, bool append) {
    // PhysFS silently ignores mounting a newdir that is already mounted.
    if (newdir != NULL && PHYSFS_getMountPoint(newdir) != NULL) {
        return SDL_SetError("SDL_PhysFS_Mount: '%s' is already mounted", newdir);
    }

    if (PHYSFS_mount(newdir, mountpoint, append ? 1 : 0) == 0) {
        SDL_PhysFS_SetError("Failed to mount");
        return false;
    }

    return true;
}

/**
 * Mounts SDL's preferences directory, and makes it the write directory.
 *
 * This gives an app one place to both save files to and read them back from,
 * through the path returned by SDL_GetPrefPath():
 *
 * ```c
 * SDL_PhysFS_Init(argv[0]);
 * SDL_PhysFS_MountPrefPath("My Company", "My Game", "pref");
 * SDL_PhysFS_SaveFile("save.dat", data, size);  // Written to the pref path...
 * SDL_PhysFS_LoadFile("pref/save.dat", &size);  // ...and read back from it.
 * ```
 *
 * The preferences directory is appended to the search path.
 *
 * @param org The name of your organization, passed to SDL_GetPrefPath().
 * @param app The name of your application, passed to SDL_GetPrefPath().
 * @param mountpoint Where to mount it in the tree. NULL or "" is equivalent to "/".
 *
 * @returns true on success, false otherwise. On failure, nothing is mounted, and
 *         the write directory is left as it was.
 *
 * @sa SDL_PhysFS_Init()
 * @sa SDL_PhysFS_SetWriteDirectory()
 * @sa https://wiki.libsdl.org/SDL3/SDL_GetPrefPath
 */
bool SDLCALL SDL_PhysFS_MountPrefPath(const char *org, const char *app, const char *mountpoint) {
    char *path = SDL_GetPrefPath(org, app);
    if (path == NULL) {
        // SDL_GetPrefPath() has already set the error.
        return false;
    }

    if (!SDL_PhysFS_Mount(path, mountpoint, true)) {
        SDL_free(path);
        return false;
    }

    if (!SDL_PhysFS_SetWriteDirectory(path)) {
        PHYSFS_unmount(path);
        SDL_free(path);
        return false;
    }

    SDL_free(path);
    return true;
}

/**
 * Mounts the given file data as a mount point in PhysFS.
 *
 * The buffer is *not* copied. PhysFS reads directly out of mem for as long as
 * the archive stays mounted, so it must stay valid until after
 * SDL_PhysFS_Unmount().
 *
 * Without free_on_unmount, the caller keeps ownership of the buffer, and frees
 * it once it is unmounted. Freeing it any earlier leaves PhysFS reading freed
 * memory.
 *
 * ```c
 * size_t size;
 * void *data = SDL_PhysFS_LoadFile("assets.zip", &size);
 * SDL_PhysFS_MountFromMem(data, size, "assets.zip", "assets", false);
 * // ... use the mounted files ...
 * SDL_PhysFS_Unmount("assets.zip");
 * SDL_free(data);               // Only safe once it is unmounted.
 * ```
 *
 * With free_on_unmount, PhysFS takes ownership of mem once the mount
 * succeeds, and frees it with SDL_free() when it is unmounted, so the buffer
 * must have come from SDL_malloc(), such as from SDL_LoadFile(). Unlike the
 * closeio parameter of SDL_PhysFS_Mount_IO(), a failed mount never frees
 * mem, which stays with the caller, who can still use it another way.
 *
 * ```c
 * size_t size;
 * void *data = SDL_LoadFile("assets.zip", &size);
 * if (!SDL_PhysFS_MountFromMem(data, size, "assets.zip", "assets", true)) {
 *     SDL_free(data);           // Still ours, as the mount failed.
 * }
 * // ... use the mounted files ...
 * SDL_PhysFS_Unmount("assets.zip"); // Frees data.
 * ```
 *
 * @param mem The archive data as a file buffer. Must stay valid until the
 *            archive is unmounted.
 * @param size The size of the file buffer.
 * @param newdir Filename that can represent this stream.
 * @param mountpoint The location in the tree that the archive will be mounted.
 * @param free_on_unmount If true, PhysFS frees mem with SDL_free() when it is
 *                        unmounted. Only applies when the mount succeeds.
 *
 * @returns true on success, false otherwise, including when newdir is already
 *         mounted.
 *
 * @sa SDL_PhysFS_Mount()
 * @sa SDL_PhysFS_Mount_IO()
 * @sa SDL_PhysFS_Unmount()
 */
bool SDLCALL SDL_PhysFS_MountFromMem(const void *mem, size_t size, const char *newdir, const char *mountpoint, bool free_on_unmount) {
    if (mem == NULL) {
        return SDL_InvalidParamError("mem");
    }
    if (size == 0) {
        SDL_SetError("SDL_PhysFS_MountFromMem: Cannot mount a data size of 0");
        return false;
    }

    // PhysFS silently ignores mounting a newdir that is already mounted, which
    // would never free the buffer.
    if (newdir != NULL && PHYSFS_getMountPoint(newdir) != NULL) {
        SDL_SetError("SDL_PhysFS_MountFromMem: '%s' is already mounted", newdir);
        return false;
    }

    // PhysFS only calls the free function once the mount has succeeded.
    if (PHYSFS_mountMemory(mem, (PHYSFS_uint64)size, free_on_unmount ? SDL_free : NULL, newdir, mountpoint, 1) == 0) {
        SDL_PhysFS_SetError("Failed to mount internal memory");
        return false;
    }

    return true;
}

/**
 * Mounts the given IOStream as a mount point in PhysFS.
 *
 * The stream is read into a buffer that PhysFS then owns and frees on unmount,
 * so unlike SDL_PhysFS_MountFromMem() there is nothing for the caller to
 * keep alive or free afterwards.
 *
 * @param src The IOStream to mount.
 * @param newdir Filename that can represent this stream.
 * @param mountpoint The location in the tree that the archive will be mounted.
 * @param closeio if true, calls SDL_CloseIO() on src before returning, even in the case of an error.
 *
 * @returns true on success, false otherwise, including when newdir is already
 *         mounted.
 *
 * @sa SDL_PhysFS_Mount()
 */
bool SDLCALL SDL_PhysFS_Mount_IO(SDL_IOStream *src, const char *newdir, const char *mountpoint, bool closeio) {
    if (src == NULL) {
        return SDL_InvalidParamError("src");
    }

    size_t size = 0;
    void *data = SDL_LoadFile_IO(src, &size, closeio);
    if (data == NULL) {
        return false;
    }

    // PhysFS frees the buffer on unmount, but a failed mount leaves it with us.
    if (!SDL_PhysFS_MountFromMem(data, size, newdir, mountpoint, true)) {
        SDL_free(data);
        return false;
    }

    return true;
}

/**
 * Unmounts the given directory or archive.
 *
 * @param olddir The directory that was supplied to MountPhysFS's newdir.
 *
 * @returns true on success, false otherwise.
 *
 * @sa SDL_PhysFS_Mount()
 */
bool SDLCALL SDL_PhysFS_Unmount(const char *olddir) {
    if (PHYSFS_unmount(olddir) == 0) {
        SDL_PhysFS_SetError("Failed to unmount old directory");
        return false;
    }

    return true;
}

/**
 * Reports the latest PhysFS error to SDL, and the matching SDL_IOStatus.
 *
 * PHYSFS_getLastErrorCode() resets the error code once it is read, so this
 * reads it only once, and uses it for both the message and the status. As this
 * is only called on failure, it never reports SDL_IO_STATUS_READY.
 *
 * @internal
 */
static void SDL_PhysFS_IOError(const char *description, SDL_IOStatus *status) {
    const PHYSFS_ErrorCode err = PHYSFS_getLastErrorCode();
    SDL_IOStatus result = SDL_IO_STATUS_ERROR;
    if (err == PHYSFS_ERR_OK) {
        // PhysFS did not report why, so do not append its "no error" string.
        SDL_SetError("%s", description);
    }
    else {
        SDL_SetError("%s (%s)", description, PHYSFS_getErrorByCode(err));
        result = SDL_PhysFS_IOStatus((int)err);
    }

    if (status != NULL) {
        *status = result;
    }
}

/**
 * The PhysFS file behind a SDL_IOStream callback's userdata, or NULL with an
 * error set and `status` set to SDL_IO_STATUS_ERROR.
 *
 * @internal
 */
static PHYSFS_File *SDL_PhysFS_StreamFile(void *userdata, SDL_IOStatus *status) {
    SDL_PhysFS_Stream *stream = (SDL_PhysFS_Stream *)userdata;
    if (stream == NULL || stream->file == NULL) {
        if (stream == NULL) {
            SDL_InvalidParamError("userdata");
        }
        else {
            SDL_SetError("SDL_PhysFS: The file was closed when PhysFS shut down");
        }
        if (status != NULL) {
            *status = SDL_IO_STATUS_ERROR;
        }
        return NULL;
    }

    return stream->file;
}

/**
 * SDL_IOStream callback: size.
 *
 * @internal
 */
static Sint64 SDLCALL SDL_PhysFS_GetIOSize(void *userdata) {
    PHYSFS_File *handle = SDL_PhysFS_StreamFile(userdata, NULL);
    PHYSFS_sint64 len;

    if (handle == NULL) {
        return -1;
    }

    len = PHYSFS_fileLength(handle);
    if (len < 0) {
        SDL_PhysFS_IOError("Cannot determine file size", NULL);
        return -1;
    }

    return (Sint64) len;
}

/**
 * SDL_IOStream callback: seek.
 *
 * @internal
 */
static Sint64 SDLCALL SDL_PhysFS_SeekIO(void *userdata, Sint64 offset, SDL_IOWhence whence) {
    PHYSFS_File *handle = SDL_PhysFS_StreamFile(userdata, NULL);
    PHYSFS_sint64 pos = 0;

    if (handle == NULL) {
        return -1;
    }

    if (whence == SDL_IO_SEEK_SET) {
        pos = (PHYSFS_sint64) offset;
    }
    else if (whence == SDL_IO_SEEK_CUR) {
        const PHYSFS_sint64 current = PHYSFS_tell(handle);
        if (current < 0) {
            SDL_PhysFS_IOError("Cannot find position in file", NULL);
            return -1;
        }

        if (offset == 0) {
            return (Sint64) current;
        }

        // current is non-negative, so only a positive offset can overflow.
        if (offset > 0 && current > SDL_MAX_SINT64 - offset) {
            SDL_SetError("SDL_PhysFS_SeekIO: Seek offset out of range");
            return -1;
        }

        pos = current + ((PHYSFS_sint64) offset);
    }
    else if (whence == SDL_IO_SEEK_END) {
        const PHYSFS_sint64 len = PHYSFS_fileLength(handle);
        if (len < 0) {
            SDL_PhysFS_IOError("Cannot find end of file", NULL);
            return -1;
        }

        // len is non-negative, so only a positive offset can overflow.
        if (offset > 0 && len > SDL_MAX_SINT64 - offset) {
            SDL_SetError("SDL_PhysFS_SeekIO: Seek offset out of range");
            return -1;
        }

        pos = len + ((PHYSFS_sint64) offset);
    }
    else {
        SDL_InvalidParamError("whence");
        return -1;
    }

    if (pos < 0) {
        SDL_SetError("SDL_PhysFS_SeekIO: Attempt to seek past start of file");
        return -1;
    }

    if (!PHYSFS_seek(handle, (PHYSFS_uint64)pos)) {
        SDL_PhysFS_IOError("Failed to seek in file", NULL);
        return -1;
    }

    return (Sint64) pos;
}

/**
 * SDL_IOStream callback: read.
 *
 * @internal
 */
static size_t SDLCALL SDL_PhysFS_ReadIO(void *userdata, void *ptr, size_t size, SDL_IOStatus *status) {
    PHYSFS_File *handle = SDL_PhysFS_StreamFile(userdata, status);
    PHYSFS_sint64 rc;

    if (handle == NULL) {
        return 0;
    }

    rc = PHYSFS_readBytes(handle, ptr, (PHYSFS_uint64)size);
    if (rc < 0) {
        SDL_PhysFS_IOError("Failed to read file", status);
        rc = 0;
    }
    else if (rc == 0 && size > 0) {
        // A zero-byte read at the end of the file is a clean end-of-file, not an error.
        if (PHYSFS_eof(handle)) {
            if (status != NULL) {
                *status = SDL_IO_STATUS_EOF;
            }
        }
        else {
            SDL_PhysFS_IOError("Failed to read file", status);
        }
    }

    return (size_t)rc;
}

/**
 * SDL_IOStream callback: write.
 *
 * @internal
 */
static size_t SDLCALL SDL_PhysFS_WriteIO(void *userdata, const void *ptr, size_t size, SDL_IOStatus *status) {
    PHYSFS_File *handle = SDL_PhysFS_StreamFile(userdata, status);
    PHYSFS_sint64 wc;

    if (handle == NULL) {
        return 0;
    }

    wc = PHYSFS_writeBytes(handle, ptr, (PHYSFS_uint64)size);
    if (wc < 0 || (PHYSFS_uint64)wc < (PHYSFS_uint64)size) {
        // PhysFS only writes fewer bytes than asked for when something failed.
        SDL_PhysFS_IOError("Failed to write file", status);
        if (wc < 0) {
            wc = 0;
        }
    }

    return (size_t)wc;
}

/**
 * SDL_IOStream callback: flush.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_FlushIO(void *userdata, SDL_IOStatus *status) {
    PHYSFS_File *handle = SDL_PhysFS_StreamFile(userdata, status);
    if (handle == NULL) {
        return false;
    }

    if (PHYSFS_flush(handle) != 0) {
        return true;
    }

    SDL_PhysFS_IOError("Failed to flush file", status);
    return false;
}

/**
 * SDL_IOStream callback: close.
 *
 * If PhysFS fails to close the handle, such as when the final flush of a file
 * open for writing fails, this reports the error and returns false. PhysFS
 * keeps such a handle in its list of open files, and SDL_CloseIO() frees the
 * stream regardless, so there is no way left to retry the close. The handle
 * stays with PhysFS until SDL_PhysFS_Quit() closes it, which only succeeds once
 * the handle can be flushed.
 *
 * A stream whose file SDL_PhysFS_Quit() already closed just closes.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_CloseIO(void *userdata) {
    SDL_PhysFS_Stream *stream = (SDL_PhysFS_Stream *)userdata;
    if (stream == NULL) {
        return SDL_InvalidParamError("userdata");
    }

    // SDL_CloseIO() frees the stream whatever this returns, so the record goes
    // too.
    PHYSFS_File *handle = stream->file;
    SDL_PhysFS_UnlinkStream(stream);
    SDL_free(stream);
    if (handle == NULL) {
        return true;
    }

    // PHYSFS_close() flushes too, but flushing first reports a failed write of
    // buffered data as such, rather than as a failed close.
    if (!PHYSFS_flush(handle)) {
        SDL_PhysFS_IOError("Failed to flush file", NULL);
        return false;
    }

    if (!PHYSFS_close(handle)) {
        SDL_PhysFS_IOError("Failed to close file", NULL);
        return false;
    }

    return true;
}

/**
 * Creates a SDL_IOStream based on the given PHYSFS_File.
 *
 * On success, the stream takes ownership of the handle, and closes it with
 * SDL_CloseIO(). If closing the handle fails, SDL_CloseIO() returns false, and
 * the handle stays open in PhysFS until SDL_PhysFS_Quit().
 *
 * A stream still open at SDL_PhysFS_Quit() has its handle closed there. The
 * stream itself stays valid: it fails to read or write from then on, and still
 * has to be closed with SDL_CloseIO().
 *
 * @param handle The PhysFS file handle to wrap.
 *
 * @returns The SDL_IOStream*, or NULL on failure. Use SDL_GetError() for details. On failure, the caller keeps ownership of the handle, and must close it with PHYSFS_close().
 */
SDL_PHYSFS_DEF SDL_IOStream * SDLCALL SDL_PhysFS_IOFromHandle(PHYSFS_File *handle) {
    if (handle == NULL) {
        SDL_InvalidParamError("handle");
        return NULL;
    }

    SDL_PhysFS_Stream *stream = (SDL_PhysFS_Stream *)SDL_malloc(sizeof(SDL_PhysFS_Stream));
    if (stream == NULL) {
        return NULL;
    }
    stream->file = handle;
    stream->prev = NULL;
    stream->next = NULL;

    SDL_IOStreamInterface iface;
    SDL_INIT_INTERFACE(&iface);
    iface.size = SDL_PhysFS_GetIOSize;
    iface.seek  = SDL_PhysFS_SeekIO;
    iface.read  = SDL_PhysFS_ReadIO;
    iface.write = SDL_PhysFS_WriteIO;
    iface.flush = SDL_PhysFS_FlushIO;
    iface.close = SDL_PhysFS_CloseIO;
    SDL_IOStream *io = SDL_OpenIO(&iface, stream);
    if (io == NULL) {
        SDL_free(stream);
        return NULL;
    }

    // Listed, so SDL_PhysFS_Quit() can close the file behind it.
    stream->next = SDL_PhysFS_streams;
    if (SDL_PhysFS_streams != NULL) {
        SDL_PhysFS_streams->prev = stream;
    }
    SDL_PhysFS_streams = stream;
    return io;
}

/**
 * Opens a SDL_IOStream to the given file in PhysFS, for reading, writing or
 * appending.
 *
 * The mode works like the one given to SDL_IOFromFile():
 *
 * - NULL: Same as "rb".
 * - "r": Reads a file from the search path.
 * - "w": Writes a file in the write directory, replacing it if it exists.
 * - "a": Appends to a file in the write directory, creating it if needed.
 *
 * A "b" in the mode is accepted and ignored, as PhysFS never translates line
 * endings. PhysFS cannot open a file for reading and writing at once, so modes
 * with a "+" are unsupported.
 *
 * As with SDL_PhysFS_SaveFile(), files are written relative to the write
 * directory, while files are read through the search path.
 *
 * ```c
 * SDL_IOStream *io = SDL_PhysFS_IOFromFile("log.txt", "a");
 * SDL_IOprintf(io, "Started\n");
 * SDL_CloseIO(io);
 * ```
 *
 * @param file The file to open.
 * @param mode A string of "r", "w" or "a", optionally followed by "b", or
 *             NULL to read.
 *
 * @returns The resulting SDL_IOStream*, which must be freed with SDL_CloseIO() afterwards. NULL on failure, use SDL_GetError() to see details.
 *
 * @sa SDL_PhysFS_SetWriteDirectory()
 * @sa https://wiki.libsdl.org/SDL3/SDL_IOFromFile
 */
SDL_IOStream * SDLCALL SDL_PhysFS_IOFromFile(const char *file, const char *mode) {
    if (file == NULL) {
        SDL_InvalidParamError("file");
        return NULL;
    }
    if (mode == NULL) {
        mode = "rb";
    }
    if ((mode[0] != 'r' && mode[0] != 'w' && mode[0] != 'a')) {
        SDL_InvalidParamError("mode");
        return NULL;
    }
    for (const char *flag = mode + 1; *flag != '\0'; flag++) {
        if (*flag == '+') {
            SDL_SetError("SDL_PhysFS_IOFromFile: PhysFS cannot open '%s' for reading and writing at once", file);
            return NULL;
        }
        if (*flag != 'b') {
            SDL_InvalidParamError("mode");
            return NULL;
        }
    }

    PHYSFS_File *handle = NULL;
    if (mode[0] == 'r') {
        handle = PHYSFS_openRead(file);
        if (handle == NULL) {
            SDL_PhysFS_SetError("Failed to open file for reading");
            return NULL;
        }
    }
    else if (mode[0] == 'w') {
        handle = PHYSFS_openWrite(file);
        if (handle == NULL) {
            SDL_PhysFS_SetError("Failed to open file for writing");
            return NULL;
        }
    }
    else {
        handle = PHYSFS_openAppend(file);
        if (handle == NULL) {
            SDL_PhysFS_SetError("Failed to open file for appending");
            return NULL;
        }
    }

    SDL_IOStream *io = SDL_PhysFS_IOFromHandle(handle);
    if (io == NULL) {
        // The handle is still ours when the stream could not be created.
        PHYSFS_close(handle);
        return NULL;
    }

    return io;
}

/**
 * Loads a bitmap file from PhysFS into an SDL_Surface.
 *
 * @param file The BMP file to load.
 *
 * @returns The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface * SDLCALL SDL_PhysFS_LoadBMP(const char *file) {
    SDL_IOStream *io = SDL_PhysFS_IOFromFile(file, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadBMP_IO(io, 1);
}

/**
 * Loads a JPG file from PhysFS.
 *
 * @param file The JPG file to load.
 *
 * @returns The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface * SDLCALL SDL_PhysFS_LoadJPG(const char *file) {
#if SDL_VERSION_ATLEAST(3, 6, 0)
    SDL_IOStream *io = SDL_PhysFS_IOFromFile(file, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadJPG_IO(io, true);
#else
    (void)file;
    SDL_SetError("SDL_PhysFS_LoadJPG requires SDL 3.6.0 or newer");
    return NULL;
#endif
}

/**
 * Loads a PNG file from PhysFS.
 *
 * @param file The PNG file to load.
 *
 * @returns The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface * SDLCALL SDL_PhysFS_LoadPNG(const char *file) {
#if SDL_VERSION_ATLEAST(3, 4, 0)
    SDL_IOStream *io = SDL_PhysFS_IOFromFile(file, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadPNG_IO(io, 1);
#else
    (void)file;
    SDL_SetError("SDL_PhysFS_LoadPNG requires SDL 3.4.0 or newer");
    return NULL;
#endif
}

/**
 * Loads a surface from any supported image format through PhysFS.
 *
 * @param file The image file to load.
 *
 * @returns The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface * SDLCALL SDL_PhysFS_LoadSurface(const char *file) {
#if SDL_VERSION_ATLEAST(3, 4, 0)
    SDL_IOStream *io = SDL_PhysFS_IOFromFile(file, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadSurface_IO(io, true);
#else
    (void)file;
    SDL_SetError("SDL_PhysFS_LoadSurface requires SDL 3.4.0 or newer");
    return NULL;
#endif
}

/**
 * Loads a WAVE file from PhysFS.
 *
 * @param path The WAVE file to load.
 * @param spec Filled in with the audio format of the file.
 * @param audio_buf Filled in with an audio buffer, to be freed with SDL_free().
 * @param audio_len Filled in with the length of the audio buffer, in bytes.
 *
 * @returns true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @sa https://wiki.libsdl.org/SDL3/SDL_LoadWAV
 */
bool SDLCALL SDL_PhysFS_LoadWAV(const char *path, SDL_AudioSpec *spec, Uint8 **audio_buf, Uint32 *audio_len) {
    SDL_IOStream *io = SDL_PhysFS_IOFromFile(path, NULL);
    if (io == NULL) {
        return false;
    }

    return SDL_LoadWAV_IO(io, 1, spec, audio_buf, audio_len);
}

/**
 * Loads all the data from a file in PhysFS.
 *
 * The returned buffer always has a null terminator written one byte past
 * datasize, so text files can be used as a C string directly.
 *
 * Either the whole file is returned or the call fails: if the file turns out to
 * hold less data than its reported length, as happens with a truncated or
 * corrupt archive, this fails rather than returning a partial buffer.
 *
 * @param file The file to load.
 * @param datasize Where to put the resulting size of the file.
 *
 * @returns A new memory buffer containing all the data from the file. NULL on failure, use SDL_GetError() for details.
 */
void * SDLCALL SDL_PhysFS_LoadFile(const char *file, size_t *datasize) {
    if (datasize != NULL) {
        *datasize = 0;
    }

    if (file == NULL) {
        SDL_InvalidParamError("file");
        return NULL;
    }

    SDL_IOStream *io = SDL_PhysFS_IOFromFile(file, NULL);
    if (io == NULL) {
        return NULL;
    }

    // The file, plus the null terminator, has to fit in a size_t. On 32-bit
    // platforms a file of 4GB or more would otherwise wrap around.
    const Sint64 size = SDL_GetIOSize(io);
    if (size < 0 || (Uint64)size >= SDL_SIZE_MAX) {
        if (size >= 0) {
            SDL_SetError("SDL_PhysFS_LoadFile: '%s' is too large to load into memory", file);
        }
        SDL_CloseIO(io);
        return NULL;
    }

    // SDL_LoadFile_IO() returns whatever it managed to read, so a file that
    // ends early, as in a truncated or corrupt archive, is caught here.
    size_t read = 0;
    void *data = SDL_LoadFile_IO(io, &read, false);
    if (data != NULL && read != (size_t)size) {
        if (SDL_GetIOStatus(io) == SDL_IO_STATUS_EOF) {
            SDL_SetError("SDL_PhysFS_LoadFile: Unexpected end of '%s' after %" SDL_PRIu64 " of %" SDL_PRIs64 " bytes",
                file, (Uint64)read, size);
        }
        SDL_free(data);
        data = NULL;
    }
    SDL_CloseIO(io);

    if (data != NULL && datasize != NULL) {
        *datasize = read;
    }

    return data;
}

/**
 * Writes all the given data to a file in the write directory.
 *
 * This is the counterpart to SDL_PhysFS_LoadFile(). The file is always
 * replaced, so a datasize of 0 creates an empty file, or truncates an existing
 * one.
 *
 * The data has only been written once the file is closed, so if closing it
 * fails, such as when its final flush fails, so does this. PhysFS then keeps the
 * file open until SDL_PhysFS_Quit().
 *
 * @param file The file to write, relative to the write directory.
 * @param data The data to write. May be NULL only when datasize is 0.
 * @param datasize The number of bytes to write.
 *
 * @returns true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @sa SDL_PhysFS_LoadFile()
 * @sa SDL_PhysFS_SetWriteDirectory()
 * @sa https://wiki.libsdl.org/SDL3/SDL_SaveFile
 */
bool SDLCALL SDL_PhysFS_SaveFile(const char *file, const void *data, size_t datasize) {
    if (file == NULL) {
        return SDL_InvalidParamError("file");
    }

    if (data == NULL && datasize > 0) {
        return SDL_InvalidParamError("data");
    }

    PHYSFS_File *handle = PHYSFS_openWrite(file);
    if (handle == NULL) {
        SDL_PhysFS_SetError("Failed to open file for writing");
        return false;
    }

    // PhysFS only writes fewer bytes than asked for when something failed.
    if (datasize > 0) {
        const PHYSFS_sint64 written = PHYSFS_writeBytes(handle, data, (PHYSFS_uint64)datasize);
        if (written < 0 || (PHYSFS_uint64)written < (PHYSFS_uint64)datasize) {
            SDL_PhysFS_SetError("Failed to write data to file");
            PHYSFS_close(handle);
            return false;
        }
    }

    // Closing flushes the data out, so the write has only succeeded once the
    // handle is closed.
    if (!PHYSFS_close(handle)) {
        SDL_PhysFS_SetError("Failed to close file");
        return false;
    }

    return true;
}

/**
 * Sets the directory where PhysFS will write files.
 *
 * @returns true on success, false otherwise.
 *
 * @sa SDL_PhysFS_SaveFile()
 */
bool SDLCALL SDL_PhysFS_SetWriteDirectory(const char *path) {
    if (PHYSFS_setWriteDir(path) == 0) {
        SDL_PhysFS_SetError("Failed to set write directory");
        return false;
    }

    return true;
}

/**
 * Gets the current PhysFS write directory.
 *
 * @returns The current write directory, or NULL if none is set.
 *
 * @sa SDL_PhysFS_SetWriteDirectory()
 */
const char * SDLCALL SDL_PhysFS_GetWriteDirectory(void) {
    return PHYSFS_getWriteDir();
}

/**
 * Creates a directory, along with any missing parent directories, in the write
 * directory.
 *
 * Succeeds if the directory already exists.
 *
 * @param path The directory to create, in platform-independent notation.
 *
 * @returns true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @sa SDL_PhysFS_SetWriteDirectory()
 * @sa SDL_PhysFS_RemovePath()
 */
bool SDLCALL SDL_PhysFS_CreateDirectory(const char *path) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }

    if (PHYSFS_mkdir(path) == 0) {
        SDL_PhysFS_SetError("Failed to create directory");
        return false;
    }

    return true;
}

/**
 * Deletes a file or directory from the write directory.
 *
 * Directories must be empty before they can be removed.
 *
 * @param path The file or directory to delete, in platform-independent notation.
 *
 * @returns true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @sa SDL_PhysFS_SetWriteDirectory()
 * @sa SDL_PhysFS_CreateDirectory()
 */
bool SDLCALL SDL_PhysFS_RemovePath(const char *path) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }

    if (PHYSFS_delete(path) == 0) {
        SDL_PhysFS_SetError("Failed to remove path");
        return false;
    }

    return true;
}

/**
 * State shared between SDL_PhysFS_EnumerateDirectory() and its PhysFS callback.
 *
 * @internal
 */
typedef struct SDL_PhysFS_EnumerateData {
    SDL_EnumerateDirectoryCallback callback;
    void *userdata;
    const char *dirname;
    bool failed;
} SDL_PhysFS_EnumerateData;

/**
 * The callback that will be used for SDL_PhysFS directory enumeration.
 *
 * @internal
 */
static PHYSFS_EnumerateCallbackResult SDL_PhysFS_EnumerateCallback(void *data, const char *origdir, const char *fname) {
    (void)origdir;
    SDL_PhysFS_EnumerateData *enumData = (SDL_PhysFS_EnumerateData *)data;
    switch (enumData->callback(enumData->userdata, enumData->dirname, fname)) {
        case SDL_ENUM_SUCCESS:
            return PHYSFS_ENUM_STOP;
        case SDL_ENUM_FAILURE:
            enumData->failed = true;
            return PHYSFS_ENUM_ERROR;
        default:
            return PHYSFS_ENUM_OK;
    }
}

/**
 * Enumerate a directory in PhysFS through a callback function.
 *
 * The callback is called once for each entry in the directory, until all
 * entries have been provided or the callback returns SDL_ENUM_SUCCESS or
 * SDL_ENUM_FAILURE.
 *
 * As with SDL_EnumerateDirectory(), the `dirname` passed to the callback
 * always ends with a `/`, so `dirname` followed by `fname` is the full path of
 * the entry. When enumerating the root ("" or "/"), `dirname` is "" so paths
 * stay relative.
 *
 * @param path The path of the directory to enumerate.
 * @param callback A function that is called for each entry in the directory.
 * @param userdata A pointer that is passed to the callback.
 *
 * @returns true on success or if the callback returned SDL_ENUM_SUCCESS, or
 *         false if there was a problem or the callback returned
 *         SDL_ENUM_FAILURE. Use SDL_GetError() for details.
 *
 */
bool SDLCALL SDL_PhysFS_EnumerateDirectory(const char *path, SDL_EnumerateDirectoryCallback callback, void *userdata) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }
    if (callback == NULL) {
        return SDL_InvalidParamError("callback");
    }

    // Give the callback a dirname with a trailing slash, as SDL does.
    char *dirname = NULL;
    const size_t length = SDL_strlen(path);
    if (length == 0 || SDL_strcmp(path, "/") == 0) {
        dirname = SDL_strdup("");
    } else if (path[length - 1] == '/') {
        dirname = SDL_strdup(path);
    } else if (SDL_asprintf(&dirname, "%s/", path) < 0) {
        dirname = NULL;
    }
    if (dirname == NULL) {
        return false;
    }

    SDL_PhysFS_EnumerateData data;
    data.callback = callback;
    data.userdata = userdata;
    data.dirname = dirname;
    data.failed = false;

    bool result = true;
    if (PHYSFS_enumerate(path, SDL_PhysFS_EnumerateCallback, &data) == 0) {
        if (data.failed) {
            // Keep the callback's own error, and clear PHYSFS_ERR_APP_CALLBACK.
            PHYSFS_getLastErrorCode();
        } else {
            SDL_PhysFS_SetError("Failed to enumerate directory");
        }
        result = false;
    }

    SDL_free(dirname);
    return result;
}

/**
 * Converts a PhysFS timestamp, in seconds, to an SDL_Time, in nanoseconds.
 *
 * PhysFS reports -1 for timestamps an archive does not carry, which becomes 0.
 *
 * @internal
 */
static SDL_Time SDL_PhysFS_StatTime(PHYSFS_sint64 seconds) {
    if (seconds < 0) {
        return 0;
    }

    return (SDL_Time)seconds * SDL_NS_PER_SECOND;
}

/**
 * Queries information about a path in the search path.
 *
 * Besides whether the path exists, this reports whether it is a file or a
 * directory, which is what makes it possible to recurse through
 * SDL_PhysFS_EnumerateDirectory().
 *
 * ```c
 * SDL_PathInfo info;
 * if (SDL_PhysFS_GetPathInfo("res/test.txt", &info)) {
 *     SDL_Log("%s, %" SDL_PRIu64 " bytes",
 *         info.type == SDL_PATHTYPE_DIRECTORY ? "directory" : "file", info.size);
 * }
 * ```
 *
 * PhysFS never follows symbolic links, so a symlink is reported as
 * SDL_PATHTYPE_OTHER rather than the type of whatever it points at. Archives
 * that carry no timestamps report 0 for the time fields.
 *
 * @param path The path to query, in platform-independent notation.
 * @param info Where to put the resulting information. May be NULL to only test
 *             whether the path exists.
 *
 * @returns true on success, false if the path does not exist or could not be
 *         queried. Use SDL_GetError() for details.
 *
 * @sa SDL_PhysFS_EnumerateDirectory()
 */
bool SDLCALL SDL_PhysFS_GetPathInfo(const char *path, SDL_PathInfo *info) {
    if (info != NULL) {
        SDL_zerop(info);
    }

    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }

    PHYSFS_Stat stat;
    if (PHYSFS_stat(path, &stat) == 0) {
        SDL_PhysFS_SetError("Failed to query path information");
        return false;
    }

    if (info == NULL) {
        return true;
    }

    switch (stat.filetype) {
        case PHYSFS_FILETYPE_REGULAR:
            info->type = SDL_PATHTYPE_FILE;
            break;
        case PHYSFS_FILETYPE_DIRECTORY:
            info->type = SDL_PATHTYPE_DIRECTORY;
            break;
        case PHYSFS_FILETYPE_SYMLINK:
        case PHYSFS_FILETYPE_OTHER:
        default:
            info->type = SDL_PATHTYPE_OTHER;
            break;
    }

    // PhysFS reports -1 for the size of directories and of anything unknown.
    if (stat.filesize > 0) {
        info->size = (Uint64)stat.filesize;
    }

    info->create_time = SDL_PhysFS_StatTime(stat.createtime);
    info->modify_time = SDL_PhysFS_StatTime(stat.modtime);
    info->access_time = SDL_PhysFS_StatTime(stat.accesstime);

    return true;
}

/**
 * Enumerate a directory tree in PhysFS, filtered by an optional pattern.
 *
 * This works the same as SDL_GlobDirectory(), with the same pattern rules: `*`
 * matches any number of characters and `?` matches one, but neither crosses a
 * `/`, so a pattern only descends into subdirectories through its own path
 * separators. A NULL pattern matches every file and directory in the whole
 * tree. SDL_GLOB_CASEINSENSITIVE matches regardless of case.
 *
 * The returned paths are relative to `path`.
 *
 * ```c
 * int count;
 * char **files = SDL_PhysFS_GlobDirectory("assets/sprites", "*.png", 0, &count);
 * for (int i = 0; i < count; i++) {
 *     SDL_Log("%s", files[i]); // "player.png"
 * }
 * SDL_free(files);
 * ```
 *
 * @param path The path of the directory to enumerate. "" or NULL is the root.
 * @param pattern The pattern that files in the directory must match. Can be NULL.
 * @param flags SDL_GLOB_* bitflags that affect this search.
 * @param count On return, the number of entries in the returned array. Can be NULL.
 *
 * @returns A NULL-terminated array of strings, or NULL on failure. Use
 *         SDL_GetError() for details. This is a single allocation that should
 *         be freed with SDL_free() when it is no longer needed.
 *
 * @sa SDL_PhysFS_EnumerateDirectory()
 * @sa https://wiki.libsdl.org/SDL3/SDL_GlobDirectory
 */
char ** SDLCALL SDL_PhysFS_GlobDirectory(const char *path, const char *pattern, SDL_GlobFlags flags, int *count) {
    if (count != NULL) {
        *count = 0;
    }

    // SDL treats a path of "/" as having a one character prefix to strip from
    // each result, while SDL_PhysFS_EnumerateDirectory() gives the root an
    // empty dirname, so the root is always passed as "".
    if (path == NULL || SDL_strcmp(path, "/") == 0) {
        path = "";
    }

    // SDL's globbing works on any SDL_Storage, so going through PhysFS's one
    // gets the exact same matching rules.
    SDL_Storage *storage = SDL_PhysFS_OpenStorage();
    if (storage == NULL) {
        return NULL;
    }

    char **result = SDL_GlobStorageDirectory(storage, path, pattern, flags, count);
    SDL_CloseStorage(storage);
    return result;
}

/**
 * State shared between SDL_PhysFS_ExtractDirectory() and its callback.
 *
 * @internal
 */
typedef struct SDL_PhysFS_ExtractData {
    const char *dest;
    size_t prefixLength;
} SDL_PhysFS_ExtractData;

/**
 * Copies a file from PhysFS to the real file system, a chunk at a time.
 *
 * @internal
 */
static bool SDL_PhysFS_ExtractFile(const char *source, const char *dest) {
    SDL_IOStream *in = SDL_PhysFS_IOFromFile(source, NULL);
    if (in == NULL) {
        return false;
    }

    SDL_IOStream *out = SDL_IOFromFile(dest, "wb");
    if (out == NULL) {
        SDL_CloseIO(in);
        return false;
    }

    bool result = true;
    char buffer[8192];
    for (;;) {
        const size_t bytes = SDL_ReadIO(in, buffer, sizeof(buffer));
        if (bytes == 0) {
            // A short read is only the end when the stream says it is.
            result = SDL_GetIOStatus(in) == SDL_IO_STATUS_EOF;
            break;
        }

        if (SDL_WriteIO(out, buffer, bytes) != bytes) {
            result = false;
            break;
        }
    }

    SDL_CloseIO(in);

    // Closing flushes the data out, so the copy has only succeeded once the
    // file is closed.
    if (!SDL_CloseIO(out)) {
        result = false;
    }

    return result;
}

/**
 * The callback that will be used for each entry in SDL_PhysFS_ExtractDirectory().
 *
 * @internal
 */
static SDL_EnumerationResult SDLCALL SDL_PhysFS_ExtractCallback(void *userdata, const char *dirname, const char *fname) {
    SDL_PhysFS_ExtractData *data = (SDL_PhysFS_ExtractData *)userdata;

    char *source = NULL;
    if (SDL_asprintf(&source, "%s%s", dirname, fname) < 0) {
        return SDL_ENUM_FAILURE;
    }

    // PhysFS never hands out ".." or absolute paths, so the destination always
    // stays inside the directory being extracted to.
    char *dest = NULL;
    if (SDL_asprintf(&dest, "%s%s", data->dest, source + data->prefixLength) < 0) {
        SDL_free(source);
        return SDL_ENUM_FAILURE;
    }

    SDL_EnumerationResult result = SDL_ENUM_CONTINUE;
    SDL_PathInfo info;
    if (!SDL_PhysFS_GetPathInfo(source, &info)) {
        result = SDL_ENUM_FAILURE;
    }
    else if (info.type == SDL_PATHTYPE_DIRECTORY) {
        if (!SDL_CreateDirectory(dest) || !SDL_PhysFS_EnumerateDirectory(source, SDL_PhysFS_ExtractCallback, data)) {
            result = SDL_ENUM_FAILURE;
        }
    }
    else if (info.type == SDL_PATHTYPE_FILE) {
        if (!SDL_PhysFS_ExtractFile(source, dest)) {
            result = SDL_ENUM_FAILURE;
        }
    }

    SDL_free(dest);
    SDL_free(source);
    return result;
}

/**
 * Extracts a directory from PhysFS onto the real file system.
 *
 * Copies every file and directory under `path`, such as the contents of a
 * mounted archive, into `dest`, which is created along with any missing
 * parent directories. Existing files are overwritten. This is useful for
 * handing the contents of an archive to something that cannot read through
 * PhysFS, such as a library that only takes real file paths.
 *
 * ```c
 * SDL_PhysFS_Mount("game.zip", "game");
 * SDL_PhysFS_ExtractDirectory("game", "/tmp/game");
 * ```
 *
 * Files are streamed rather than loaded into memory whole, so large files are
 * fine. On failure, whatever was extracted before the failure is left behind,
 * for the caller to clean up.
 *
 * @param path The directory in PhysFS to extract. "" or "/" is the root.
 * @param dest The directory on the real file system to extract into.
 *
 * @returns true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @sa SDL_PhysFS_EnumerateDirectory()
 */
bool SDLCALL SDL_PhysFS_ExtractDirectory(const char *path, const char *dest) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }
    if (dest == NULL || dest[0] == '\0') {
        return SDL_InvalidParamError("dest");
    }

    // The root is always a directory, but GetPathInfo() cannot query it.
    const bool isRoot = path[0] == '\0' || SDL_strcmp(path, "/") == 0;
    if (!isRoot) {
        SDL_PathInfo info;
        if (!SDL_PhysFS_GetPathInfo(path, &info)) {
            return false;
        }
        if (info.type != SDL_PATHTYPE_DIRECTORY) {
            return SDL_SetError("SDL_PhysFS_ExtractDirectory: '%s' is not a directory", path);
        }
    }

    if (!SDL_CreateDirectory(dest)) {
        return false;
    }

    // Give the destination a trailing slash, so entries can be appended to it.
    char *destDir = NULL;
    const size_t destLength = SDL_strlen(dest);
    if (dest[destLength - 1] == '/' || dest[destLength - 1] == '\\') {
        destDir = SDL_strdup(dest);
    }
    else if (SDL_asprintf(&destDir, "%s/", dest) < 0) {
        destDir = NULL;
    }
    if (destDir == NULL) {
        return false;
    }

    // SDL_PhysFS_EnumerateDirectory() gives the callback a dirname of path
    // with a trailing slash, or "" for the root, which is skipped to find the
    // part of each entry's path below path.
    const size_t pathLength = SDL_strlen(path);
    SDL_PhysFS_ExtractData data;
    data.dest = destDir;
    data.prefixLength = isRoot ? 0 : (path[pathLength - 1] == '/' ? pathLength : pathLength + 1);

    const bool result = SDL_PhysFS_EnumerateDirectory(path, SDL_PhysFS_ExtractCallback, &data);
    SDL_free(destDir);
    return result;
}

/**
 * SDL_StorageInterface callback: ready.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageReady(void *userdata) {
    (void)userdata;
    return PHYSFS_isInit() != 0;
}

/**
 * SDL_StorageInterface callback: enumerate.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageEnumerate(void *userdata, const char *path, SDL_EnumerateDirectoryCallback callback, void *callback_userdata) {
    (void)userdata;
    return SDL_PhysFS_EnumerateDirectory(path, callback, callback_userdata);
}

/**
 * SDL_StorageInterface callback: info.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageInfo(void *userdata, const char *path, SDL_PathInfo *info) {
    (void)userdata;
    return SDL_PhysFS_GetPathInfo(path, info);
}

/**
 * SDL_StorageInterface callback: read_file.
 *
 * As with SDL's own storage, the file has to be exactly the given length.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageReadFile(void *userdata, const char *path, void *destination, Uint64 length) {
    (void)userdata;

    SDL_IOStream *io = SDL_PhysFS_IOFromFile(path, NULL);
    if (io == NULL) {
        return false;
    }

    const Sint64 size = SDL_GetIOSize(io);
    if (size < 0 || (Uint64)size != length || length > SDL_SIZE_MAX) {
        SDL_CloseIO(io);
        return SDL_SetError("SDL_PhysFS_StorageReadFile: File length did not exactly match the destination length");
    }

    // A single read is not guaranteed to return everything that was asked for,
    // so keep reading until the buffer is full.
    size_t read = 0;
    while (read < (size_t)length) {
        const size_t bytes = SDL_ReadIO(io, (Uint8 *)destination + read, (size_t)length - read);
        if (bytes == 0) {
            if (SDL_GetIOStatus(io) == SDL_IO_STATUS_EOF) {
                SDL_SetError("SDL_PhysFS_StorageReadFile: Unexpected end of '%s'", path);
            }
            SDL_CloseIO(io);
            return false;
        }

        read += bytes;
    }

    SDL_CloseIO(io);
    return true;
}

/**
 * SDL_StorageInterface callback: write_file.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageWriteFile(void *userdata, const char *path, const void *source, Uint64 length) {
    (void)userdata;
    if (length > SDL_SIZE_MAX) {
        return SDL_SetError("SDL_PhysFS_StorageWriteFile: '%s' is too large to write", path);
    }

    return SDL_PhysFS_SaveFile(path, source, (size_t)length);
}

/**
 * SDL_StorageInterface callback: mkdir.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageMkdir(void *userdata, const char *path) {
    (void)userdata;
    return SDL_PhysFS_CreateDirectory(path);
}

/**
 * SDL_StorageInterface callback: remove.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageRemove(void *userdata, const char *path) {
    (void)userdata;
    return SDL_PhysFS_RemovePath(path);
}

/**
 * SDL_StorageInterface callback: copy.
 *
 * Reads oldpath from the search path, and writes newpath to the write
 * directory.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageCopy(void *userdata, const char *oldpath, const char *newpath) {
    (void)userdata;

    size_t size = 0;
    void *data = SDL_PhysFS_LoadFile(oldpath, &size);
    if (data == NULL) {
        return false;
    }

    const bool result = SDL_PhysFS_SaveFile(newpath, data, size);
    SDL_free(data);
    return result;
}

/**
 * Opens the PhysFS virtual file system as an SDL_Storage.
 *
 * This lets code written against SDL's storage API, such as
 * SDL_ReadStorageFile() and SDL_GlobStorageDirectory(), read from everything
 * mounted in PhysFS, including archives.
 *
 * ```c
 * SDL_PhysFS_Mount("assets.zip", "assets");
 * SDL_Storage *storage = SDL_PhysFS_OpenStorage();
 * Uint64 size;
 * if (SDL_GetStorageFileSize(storage, "assets/level1.dat", &size)) {
 *     void *data = SDL_malloc(size);
 *     SDL_ReadStorageFile(storage, "assets/level1.dat", data, size);
 *     // ...
 *     SDL_free(data);
 * }
 * SDL_CloseStorage(storage);
 * ```
 *
 * Reading, enumerating and querying paths all go through the PhysFS search
 * path. Writing, creating directories and removing paths go to the PhysFS write
 * directory, as they do in PhysFS itself, so a file written as "save.dat" is
 * read back through wherever the write directory is mounted, such as
 * "pref/save.dat" with SDL_PhysFS_MountPrefPath(). SDL_CopyStorageFile() reads its
 * source from the search path and writes its destination to the write
 * directory.
 *
 * PhysFS cannot rename paths or report free space, so SDL_RenameStoragePath()
 * and SDL_GetStorageSpaceRemaining() are unsupported.
 *
 * SDL_StorageReady() reports whether PhysFS is initialized. The storage holds
 * no state of its own, so it can be opened before PhysFS is initialized, and
 * it should be closed with SDL_CloseStorage() when it is no longer needed.
 *
 * @returns The SDL_Storage*, or NULL on failure. Use SDL_GetError() for details.
 *
 * @sa https://wiki.libsdl.org/SDL3/CategoryStorage
 */
SDL_Storage * SDLCALL SDL_PhysFS_OpenStorage(void) {
    SDL_StorageInterface iface;
    SDL_INIT_INTERFACE(&iface);
    iface.ready = SDL_PhysFS_StorageReady;
    iface.enumerate = SDL_PhysFS_StorageEnumerate;
    iface.info = SDL_PhysFS_StorageInfo;
    iface.read_file = SDL_PhysFS_StorageReadFile;
    iface.write_file = SDL_PhysFS_StorageWriteFile;
    iface.mkdir = SDL_PhysFS_StorageMkdir;
    iface.remove = SDL_PhysFS_StorageRemove;
    iface.copy = SDL_PhysFS_StorageCopy;
    return SDL_OpenStorage(&iface, NULL);
}

/**
 * Finds which mounted directory or archive a file would be read from.
 *
 * When more than one mount provides the same file, it is read from the one
 * found first in the search path. This tells which one that is, such as to see
 * whether a mod has overridden a file.
 *
 * @param file The file to look for, in platform-independent notation.
 *
 * @returns The newdir that the file was mounted from, as given to
 *         SDL_PhysFS_Mount(), or NULL if it is not in the search path. Use
 *         SDL_GetError() for details. The string is owned by PhysFS, and stays
 *         valid until that directory is unmounted.
 *
 * @sa SDL_PhysFS_Mount()
 * @sa SDL_PhysFS_GetSearchPath()
 */
const char * SDLCALL SDL_PhysFS_GetRealDirectory(const char *file) {
    if (file == NULL) {
        SDL_InvalidParamError("file");
        return NULL;
    }

    const char *dir = PHYSFS_getRealDir(file);
    if (dir == NULL) {
        // Depending on the mounts it searched, PhysFS reports a missing file as
        // either not found or no error at all.
        const PHYSFS_ErrorCode err = PHYSFS_getLastErrorCode();
        if (err == PHYSFS_ERR_OK || err == PHYSFS_ERR_NOT_FOUND) {
            SDL_SetError("SDL_PhysFS_GetRealDirectory: '%s' was not found in the search path", file);
        }
        else {
            SDL_SetError("SDL_PhysFS_GetRealDirectory: Failed to find '%s' (%s)", file, PHYSFS_getErrorByCode(err));
        }
    }

    return dir;
}

/**
 * Gets where a mounted directory or archive is mounted in the tree.
 *
 * @param dir The newdir that was given to SDL_PhysFS_Mount().
 *
 * @returns The mount point, which always ends with a "/", or "/" for the root.
 *         NULL if dir is not mounted. Use SDL_GetError() for details. The
 *         string is owned by PhysFS, and stays valid until dir is unmounted.
 *
 * @sa SDL_PhysFS_Mount()
 */
const char * SDLCALL SDL_PhysFS_GetMountPoint(const char *dir) {
    if (dir == NULL) {
        SDL_InvalidParamError("dir");
        return NULL;
    }

    const char *mountpoint = PHYSFS_getMountPoint(dir);
    if (mountpoint == NULL) {
        SDL_PhysFS_SetError("Failed to find mount point");
    }

    return mountpoint;
}

/**
 * Gets every directory and archive that is mounted, in search path order.
 *
 * Files are read from the first entry in the list that has them.
 *
 * ```c
 * int count;
 * char **searchpath = SDL_PhysFS_GetSearchPath(&count);
 * for (int i = 0; i < count; i++) {
 *     SDL_Log("%s is mounted at %s", searchpath[i], SDL_PhysFS_GetMountPoint(searchpath[i]));
 * }
 * SDL_free(searchpath);
 * ```
 *
 * @param count On return, the number of entries in the returned array. Can be NULL.
 *
 * @returns A NULL-terminated array of the newdir of each mount, or NULL on
 *         failure. Use SDL_GetError() for details. This is a single
 *         allocation that should be freed with SDL_free() when it is no longer
 *         needed.
 *
 * @sa SDL_PhysFS_Mount()
 */
char ** SDLCALL SDL_PhysFS_GetSearchPath(int *count) {
    if (count != NULL) {
        *count = 0;
    }

    char **list = PHYSFS_getSearchPath();
    if (list == NULL) {
        SDL_PhysFS_SetError("Failed to get search path");
        return NULL;
    }

    // Copy it into one SDL allocation, as SDL_GlobDirectory() returns: the
    // array of pointers first, followed by the strings they point at.
    int entries = 0;
    size_t length = 0;
    for (char **entry = list; *entry != NULL; entry++) {
        length += SDL_strlen(*entry) + 1;
        entries++;
    }

    char **result = (char **)SDL_malloc(((size_t)entries + 1) * sizeof(char *) + length);
    if (result == NULL) {
        PHYSFS_freeList(list);
        return NULL;
    }

    char *strings = (char *)(result + entries + 1);
    for (int i = 0; i < entries; i++) {
        const size_t size = SDL_strlen(list[i]) + 1;
        SDL_memcpy(strings, list[i], size);
        result[i] = strings;
        strings += size;
    }
    result[entries] = NULL;
    PHYSFS_freeList(list);

    if (count != NULL) {
        *count = entries;
    }

    return result;
}

/**
 * Gets the archive types PhysFS can mount, by file extension.
 *
 * Which ones are available depends on how PhysFS was built, so this is the way
 * to find out, such as to build a file picker's filter. The extensions are
 * lowercase, without a leading ".", like "zip" and "7z".
 *
 * ```c
 * int count;
 * char **types = SDL_PhysFS_GetArchiveTypes(&count);
 * for (int i = 0; i < count; i++) {
 *     SDL_Log("Can mount .%s files", types[i]);
 * }
 * SDL_free(types);
 * ```
 *
 * @param count On return, the number of entries in the returned array. Can be NULL.
 *
 * @returns A NULL-terminated array of extensions, or NULL on failure, such as
 *          when PhysFS is not initialized. Use SDL_GetError() for details.
 *          This is a single allocation that should be freed with SDL_free()
 *          when it is no longer needed.
 *
 * @sa SDL_PhysFS_IsArchive()
 */
char ** SDLCALL SDL_PhysFS_GetArchiveTypes(int *count) {
    if (count != NULL) {
        *count = 0;
    }

    // PhysFS would report this through its allocator, which is not set up
    // before the first PHYSFS_init(), so check first.
    if (!SDL_PhysFS_WasInit()) {
        SDL_SetError("SDL_PhysFS_GetArchiveTypes: PhysFS is not initialized");
        return NULL;
    }

    const PHYSFS_ArchiveInfo **types = PHYSFS_supportedArchiveTypes();
    if (types == NULL) {
        SDL_PhysFS_SetError("Failed to get archive types");
        return NULL;
    }

    // Copy them into one SDL allocation, as SDL_GlobDirectory() returns: the
    // array of pointers first, followed by the strings they point at.
    int entries = 0;
    size_t length = 0;
    for (const PHYSFS_ArchiveInfo **type = types; *type != NULL; type++) {
        length += SDL_strlen((*type)->extension) + 1;
        entries++;
    }

    char **result = (char **)SDL_malloc(((size_t)entries + 1) * sizeof(char *) + length);
    if (result == NULL) {
        return NULL;
    }

    char *strings = (char *)(result + entries + 1);
    for (int i = 0; i < entries; i++) {
        const size_t size = SDL_strlen(types[i]->extension) + 1;
        SDL_memcpy(strings, types[i]->extension, size);
        SDL_strlwr(strings);
        result[i] = strings;
        strings += size;
    }
    result[entries] = NULL;

    if (count != NULL) {
        *count = entries;
    }

    return result;
}

/**
 * Checks whether a file is an archive type that PhysFS can mount, going by its
 * extension.
 *
 * The extension is compared without regard to case, so "Game.ZIP" counts as
 * a zip file. Only the name is checked; the file is not opened.
 *
 * ```c
 * if (SDL_PhysFS_IsArchive(path)) {
 *     SDL_PhysFS_Mount(path, "game", true);
 * }
 * ```
 *
 * @param file The file name or path to check, in any notation.
 *
 * @returns true if PhysFS can mount files with its extension, false otherwise,
 *          including when PhysFS is not initialized. Use SDL_GetError() for
 *          details.
 *
 * @sa SDL_PhysFS_GetArchiveTypes()
 * @sa SDL_PhysFS_Mount()
 */
bool SDLCALL SDL_PhysFS_IsArchive(const char *file) {
    if (file == NULL) {
        return SDL_InvalidParamError("file");
    }

    // The extension is whatever follows the last "." of the file name itself,
    // rather than of a directory it is in.
    const char *name = file;
    for (const char *c = file; *c != '\0'; c++) {
        if (*c == '/' || *c == '\\') {
            name = c + 1;
        }
    }
    const char *dot = SDL_strrchr(name, '.');
    if (dot == NULL || dot[1] == '\0') {
        return false;
    }

    // As in SDL_PhysFS_GetArchiveTypes(), check before PhysFS reports it.
    if (!SDL_PhysFS_WasInit()) {
        return SDL_SetError("SDL_PhysFS_IsArchive: PhysFS is not initialized");
    }

    const PHYSFS_ArchiveInfo **types = PHYSFS_supportedArchiveTypes();
    if (types == NULL) {
        SDL_PhysFS_SetError("Failed to get archive types");
        return false;
    }

    for (const PHYSFS_ArchiveInfo **type = types; *type != NULL; type++) {
        if (SDL_strcasecmp(dot + 1, (*type)->extension) == 0) {
            return true;
        }
    }

    return false;
}

#ifdef __cplusplus
}
#endif

#endif  // SDL_PHYSFS_IMPLEMENTATION_ONCE
#endif  // SDL_PHYSFS_IMPLEMENTATION
