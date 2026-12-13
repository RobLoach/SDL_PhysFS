/**
 * SDL_PhysFS.h v4.0.0 - PhysFS virtual file system support for SDL.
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

SDL_PHYSFS_DEF int SDL_PhysFS_GetVersion(void);
SDL_PHYSFS_DEF bool SDL_PhysFS_Init(const char* argv);
SDL_PHYSFS_DEF bool SDL_PhysFS_InitEx(const char* argv, const char* org, const char* app);
SDL_PHYSFS_DEF bool SDL_PhysFS_Quit(void);
SDL_PHYSFS_DEF bool SDL_PhysFS_Mount(const char* newDir, const char* mountPoint);
SDL_PHYSFS_DEF bool SDL_PhysFS_MountEx(const char* newDir, const char* mountPoint, bool appendToPath);
SDL_PHYSFS_DEF bool SDL_PhysFS_MountFromMemory(const unsigned char *fileData, size_t dataSize, const char* newDir, const char* mountPoint, bool freeOnUnmount);
SDL_PHYSFS_DEF bool SDL_PhysFS_MountFromIO(SDL_IOStream* src, const char* newDir, const char* mountPoint, bool closeio);
SDL_PHYSFS_DEF bool SDL_PhysFS_Unmount(const char* oldDir);
SDL_PHYSFS_DEF SDL_IOStream* SDL_PhysFS_IOFromFile(const char* filename, const char* mode);
SDL_PHYSFS_DEF SDL_Surface* SDL_PhysFS_LoadBMP(const char* filename);
SDL_PHYSFS_DEF SDL_Surface* SDL_PhysFS_LoadJPG(const char* filename);
SDL_PHYSFS_DEF SDL_Surface* SDL_PhysFS_LoadPNG(const char* filename);
SDL_PHYSFS_DEF SDL_Surface* SDL_PhysFS_LoadSurface(const char* filename);
SDL_PHYSFS_DEF bool SDL_PhysFS_LoadWAV(const char* filename, SDL_AudioSpec * spec, Uint8 ** audio_buf, Uint32 * audio_len);
SDL_PHYSFS_DEF void* SDL_PhysFS_LoadFile(const char* filename, size_t *datasize);
SDL_PHYSFS_DEF size_t SDL_PhysFS_WriteFile(const char* file, const void* buffer, size_t size);
SDL_PHYSFS_DEF bool SDL_PhysFS_SetWriteDir(const char* path);
SDL_PHYSFS_DEF const char* SDL_PhysFS_GetWriteDir(void);
SDL_PHYSFS_DEF bool SDL_PhysFS_CreateDirectory(const char* path);
SDL_PHYSFS_DEF bool SDL_PhysFS_RemovePath(const char* path);
SDL_PHYSFS_DEF char** SDL_PhysFS_LoadDirectoryFiles(const char *directory);
SDL_PHYSFS_DEF bool SDL_PhysFS_EnumerateDirectory(const char* path, SDL_EnumerateDirectoryCallback callback, void *userdata);
SDL_PHYSFS_DEF void SDL_PhysFS_FreeDirectoryFiles(char** files);
SDL_PHYSFS_DEF bool SDL_PhysFS_Exists(const char* file);
SDL_PHYSFS_DEF bool SDL_PhysFS_GetPathInfo(const char* path, SDL_PathInfo* info);
SDL_PHYSFS_DEF char** SDL_PhysFS_GlobDirectory(const char* path, const char* pattern, SDL_GlobFlags flags, int* count);
SDL_PHYSFS_DEF bool SDL_PhysFS_ExtractDirectory(const char* path, const char* dest);
SDL_PHYSFS_DEF SDL_Storage* SDL_PhysFS_OpenStorage(void);
SDL_PHYSFS_DEF const char* SDL_PhysFS_GetRealDir(const char* filename);
SDL_PHYSFS_DEF const char* SDL_PhysFS_GetMountPoint(const char* dir);
SDL_PHYSFS_DEF char** SDL_PhysFS_GetSearchPath(void);
SDL_PHYSFS_DEF SDL_IOStatus SDL_PhysFS_IOStatus(int error);
SDL_PHYSFS_DEF bool SDL_PhysFS_SetError(SDL_PRINTF_FORMAT_STRING const char* fmt, ...) SDL_PRINTF_VARARG_FUNC(1);

#ifdef _INCLUDE_PHYSFS_H_
SDL_PHYSFS_DEF SDL_IOStream *SDL_PhysFS_OpenIO(PHYSFS_File *handle);
#endif

#ifndef SDL_PhysFS_IMG_Load
/**
 * Load an image through PhysFS with SDL_image.
 *
 * @param filename A const char* representing the file to load from PhysFS.
 *
 * @return The SDL_Surface*, or NULL on failure. Use SDL_GetError() to get more information.
 */
#define SDL_PhysFS_IMG_Load(filename) (IMG_Load_IO(SDL_PhysFS_IOFromFile(filename, NULL), true))
#endif  // SDL_PhysFS_IMG_Load

#ifndef SDL_PhysFS_STBIMG_Load
/**
 * Integration with SDL_stbimage.h for image loading support with stb_image.h.
 *
 * Be sure to include both SDL_PhysFS.h and SDL_stbimage.h for this to function properly.
 *
 * @param filename A const char* representing the file to load from PhysFS.
 *
 * @return The SDL_Surface*, or NULL on failure. Use SDL_GetError() to get more information.
 *
 * @see https://github.com/DanielGibson/Snippets/blob/master/SDL_stbimage.h
 */
#define SDL_PhysFS_STBIMG_Load(filename) (STBIMG_Load_IO(SDL_PhysFS_IOFromFile(filename, NULL), true))
#endif  // SDL_PhysFS_STBIMG_Load

#ifndef SDL_PhysFS_MIX_LoadAudio
/**
 * Load a supported audio format with SDL3_mixer through PhysFS.
 *
 * @param mixer The MIX_Mixer* the audio will be played on, or NULL.
 * @param filename A const char* representing the file to load from PhysFS.
 * @param predecode A bool; true to decode the whole file into memory up front.
 *
 * @return The MIX_Audio*, or NULL on failure. Use SDL_GetError() to get more information.
 *
 * @see https://wiki.libsdl.org/SDL3_mixer/MIX_LoadAudio_IO
 */
#define SDL_PhysFS_MIX_LoadAudio(mixer, filename, predecode) (MIX_LoadAudio_IO(mixer, SDL_PhysFS_IOFromFile(filename, NULL), predecode, true))
#endif  // SDL_PhysFS_MIX_LoadAudio

#ifndef SDL_PhysFS_TTF_OpenFont
/**
 * Load a font with SDL_ttf from PhysFS, at the given size.
 *
 * @param filename A const char* representing the file to load from PhysFS.
 * @param ptsize A float point size to use for the newly-opened font.
 *
 * @return The TTF_Font*, or NULL on failure. Use SDL_GetError() to get more information.
 *
 * @see https://wiki.libsdl.org/SDL3_ttf/TTF_OpenFontIO
 */
#define SDL_PhysFS_TTF_OpenFont(filename, ptsize) (TTF_OpenFontIO(SDL_PhysFS_IOFromFile(filename, NULL), true, ptsize))
#endif  // SDL_PhysFS_TTF_OpenFont

#ifndef SDL_PhysFS_LoadSVG
/**
 * Load an SVG file from PhysFS into an SDL_Surface.
 *
 * Requires SDL 3.6.0 or newer.
 *
 * @param filename A const char* representing the file to load from PhysFS.
 *
 * @return The SDL_Surface*, or NULL on failure. Use SDL_GetError() to get more information.
 */
#if SDL_VERSION_ATLEAST(3, 6, 0)
#define SDL_PhysFS_LoadSVG(filename) (SDL_LoadSVG_IO(SDL_PhysFS_IOFromFile(filename, NULL), true))
#else
#define SDL_PhysFS_LoadSVG(filename) ((void)(filename), SDL_SetError("SDL_PhysFS_LoadSVG requires SDL 3.6.0 or newer"), (SDL_Surface*)NULL)
#endif
#endif  // SDL_PhysFS_LoadSVG

#ifndef SDL_PhysFS_AddGamepadMappings
/**
 * Load a set of gamepad mappings from PhysFS.
 *
 * @param filename A const char* representing the file to load from PhysFS.
 *
 * @return Returns the number of mappings added or -1 on failure; call SDL_GetError() for more information.
 *
 * @see https://wiki.libsdl.org/SDL3/SDL_AddGamepadMappingsFromIO
 */
#define SDL_PhysFS_AddGamepadMappings(filename) (SDL_AddGamepadMappingsFromIO(SDL_PhysFS_IOFromFile(filename, NULL), true))
#endif // SDL_PhysFS_AddGamepadMappings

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

#ifndef SDL_PhysFS_ReportError
/**
 * Reports the latest PhysFS error to SDL, along with where it happened.
 *
 * @param description A description of the error that occurred.
 *
 * @internal
 */
#define SDL_PhysFS_ReportError(description) do { SDL_PhysFS_SetError("SDL_PhysFS.h:%d: %s", __LINE__, description); } while(0)
#endif

/**
 * PhysFS Allocator Callback to malloc().
 *
 * @internal
 */
static void* SDL_PhysFS_AllocatorMalloc(PHYSFS_uint64 size) {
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
static void* SDL_PhysFS_AllocatorRealloc(void* mem, PHYSFS_uint64 size) {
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
static void SDL_PhysFS_AllocatorFree(void* mem) {
    SDL_free(mem);
}

/**
 * Get the version of SDL_PhysFS that is linked against your program.
 *
 * @return Returns the version of the linked library.
 */
int SDL_PhysFS_GetVersion(void) {
    return SDL_PHYSFS_VERSION;
}

/**
 * Initialize the PhysFS virtual file system.
 *
 * @param argv The argv[0] string passed to your program's main, passed on to PHYSFS_init(). May be NULL on most platforms.
 *
 * @return true on success, false otherwise.
 *
 * @see SDL_PhysFS_Quit()
 */
bool SDL_PhysFS_Init(const char* argv) {
    // Set up the memory functions.
    PHYSFS_Allocator allocator;
    allocator.Init = NULL;
    allocator.Deinit = NULL;
    allocator.Malloc = &SDL_PhysFS_AllocatorMalloc;
    allocator.Realloc = &SDL_PhysFS_AllocatorRealloc;
    allocator.Free = &SDL_PhysFS_AllocatorFree;
    PHYSFS_setAllocator(&allocator);

    if (PHYSFS_init(argv) == 0) {
        SDL_PhysFS_ReportError("Failed to initialize PhysFS");
        return false;
    }

    return true;
}

/**
 * Initializes the PhysFS virtual file system with access to SDL's preferences directory.
 *
 * Sets SDL's preferences directory as the PhysFS write directory, and mounts it as "/pref".
 *
 * @param argv The argv[0] string passed to your program's main, passed on to PHYSFS_init(). May be NULL on most platforms.
 * @param org The name of your organization, passed to SDL_GetPrefPath().
 * @param app The name of your application, passed to SDL_GetPrefPath().
 *
 * @return true on success, false otherwise. If setting up the preferences directory fails, PhysFS is deinitialized.
 *
 * @see SDL_PhysFS_Init()
 */
bool SDL_PhysFS_InitEx(const char* argv, const char* org, const char* app) {
    // Find the preferences path.
    char* path = SDL_GetPrefPath(org, app);
    if (path == NULL) {
        // SDL_GetPrefPath() has already set the error.
        return false;
    }

    // Initialize
    if (SDL_PhysFS_Init(argv) == false) {
        SDL_free(path);
        return false;
    }

    // Set the preferences path as the write directory, and mount it as /pref
    if (!SDL_PhysFS_SetWriteDir(path) || !SDL_PhysFS_Mount(path, "pref")) {
        SDL_free(path);
        SDL_PhysFS_Quit();
        return false;
    }
    SDL_free(path);

    return true;
}

/**
 * Close the PhysFS virtual file system.
 *
 * @return true on success, false otherwise.
 */
bool SDL_PhysFS_Quit(void) {
    if (PHYSFS_deinit() == 0) {
        SDL_PhysFS_ReportError("Failed to deinitialize PhysFS");
        return false;
    }

    // Remove the SDL allocator.
    PHYSFS_setAllocator(NULL);

    return true;
}

/**
 * Converts a PHYSFS_ErrorCode into the matching SDL_IOStatus.
 *
 * SDL_IO_STATUS_NOT_READY is never returned, as SDL treats it as a non-blocking
 * stream asking to be tried again, which would retry a failed operation forever.
 *
 * @param error The PHYSFS_ErrorCode to convert.
 *
 * @return SDL_IO_STATUS_READY for PHYSFS_ERR_OK, otherwise the SDL_IOStatus that best describes the error.
 */
SDL_IOStatus SDL_PhysFS_IOStatus(int error) {
    switch ((PHYSFS_ErrorCode)error) {
        case PHYSFS_ERR_OK: return SDL_IO_STATUS_READY;
        case PHYSFS_ERR_OTHER_ERROR: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_OUT_OF_MEMORY: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_NOT_INITIALIZED: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_IS_INITIALIZED: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_ARGV0_IS_NULL: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_UNSUPPORTED: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_PAST_EOF: return SDL_IO_STATUS_EOF;
        case PHYSFS_ERR_FILES_STILL_OPEN: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_INVALID_ARGUMENT: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_NOT_MOUNTED: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_NOT_FOUND: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_SYMLINK_FORBIDDEN: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_NO_WRITE_DIR: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_OPEN_FOR_READING: return SDL_IO_STATUS_READONLY;
        case PHYSFS_ERR_OPEN_FOR_WRITING: return SDL_IO_STATUS_WRITEONLY;
        case PHYSFS_ERR_NOT_A_FILE: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_READ_ONLY: return SDL_IO_STATUS_READONLY;
        case PHYSFS_ERR_CORRUPT: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_SYMLINK_LOOP: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_IO: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_PERMISSION: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_NO_SPACE: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_BAD_FILENAME: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_BUSY: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_DIR_NOT_EMPTY: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_OS_ERROR: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_DUPLICATE: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_BAD_PASSWORD: return SDL_IO_STATUS_ERROR;
        case PHYSFS_ERR_APP_CALLBACK: return SDL_IO_STATUS_ERROR;
    }

    // Any error code this does not know about is still an error.
    return SDL_IO_STATUS_ERROR;
}

/**
 * Sets the SDL error message, with the latest PhysFS error appended to it.
 *
 * This turns a PhysFS failure into an SDL error, for code that calls PhysFS
 * directly, such as through SDL_PhysFS_OpenIO(). The PhysFS error is appended
 * in parentheses, and left out when PhysFS has none to report.
 *
 * @code
 * PHYSFS_File* handle = PHYSFS_openRead("data.bin");
 * if (handle == NULL) {
 *     // SDL_GetError() is then "Failed to open data.bin (not found)".
 *     return SDL_PhysFS_SetError("Failed to open %s", "data.bin");
 * }
 * @endcode
 *
 * Reading the PhysFS error clears it, as PHYSFS_getLastErrorCode() does.
 *
 * @param fmt A printf()-style message format string.
 * @param ... Additional parameters matching % tokens in the fmt string, if any.
 *
 * @return false, so it can be returned straight from a failing function.
 *
 * @see https://wiki.libsdl.org/SDL3/SDL_SetError
 */
bool SDL_PhysFS_SetError(SDL_PRINTF_FORMAT_STRING const char* fmt, ...) {
    // Read the PhysFS error first, as it is cleared once it is read.
    const PHYSFS_ErrorCode err = PHYSFS_getLastErrorCode();

    if (fmt == NULL) {
        fmt = "";
    }

    char* message = NULL;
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
 * Mounts the given directory, at the given mount point.
 *
 * It is added to the end of the search path, so files that an earlier mount
 * already provides are still read from there.
 *
 * @param newDir Directory or archive to add to the path, in platform-dependent notation.
 * @param mountPoint Location in the interpolated tree that this archive will be "mounted", in platform-independent notation. NULL or "" is equivalent to "/".
 *
 * @return true on success, false otherwise.
 *
 * @see SDL_PhysFS_MountEx()
 * @see SDL_PhysFS_Unmount()
 */
bool SDL_PhysFS_Mount(const char* newDir, const char* mountPoint) {
    return SDL_PhysFS_MountEx(newDir, mountPoint, true);
}

/**
 * Mounts the given directory, at the given mount point, at either end of the
 * search path.
 *
 * Files are read from the first mount in the search path that has them, so
 * prepending a mod or patch archive layers its files over the ones that are
 * already mounted:
 *
 * @code
 * SDL_PhysFS_Mount("base.zip", "data");
 * SDL_PhysFS_MountEx("mod.zip", "data", false); // mod.zip wins over base.zip
 * @endcode
 *
 * Mounting a newDir that is already mounted does nothing, and succeeds, even if
 * it is at a different point or end of the search path. Unmount it first to
 * move it.
 *
 * @param newDir Directory or archive to add to the path, in platform-dependent notation.
 * @param mountPoint Location in the interpolated tree that this archive will be "mounted", in platform-independent notation. NULL or "" is equivalent to "/".
 * @param appendToPath true to add it to the end of the search path, or false to add it to the front, ahead of everything already mounted.
 *
 * @return true on success, false otherwise.
 *
 * @see SDL_PhysFS_Mount()
 * @see SDL_PhysFS_GetRealDir()
 * @see SDL_PhysFS_GetSearchPath()
 */
bool SDL_PhysFS_MountEx(const char* newDir, const char* mountPoint, bool appendToPath) {
    if (PHYSFS_mount(newDir, mountPoint, appendToPath ? 1 : 0) == 0) {
        SDL_PhysFS_ReportError("Failed to mount");
        return false;
    }

    return true;
}

/**
 * Mounts the given file data as a mount point in PhysFS.
 *
 * The buffer is *not* copied. PhysFS reads directly out of fileData for as long
 * as the archive stays mounted, so it must stay valid until after
 * SDL_PhysFS_Unmount().
 *
 * Without freeOnUnmount, the caller keeps ownership of the buffer, and frees it
 * itself once it is unmounted. Freeing it any earlier leaves PhysFS reading
 * freed memory.
 *
 * @code
 * size_t size;
 * void* data = SDL_PhysFS_LoadFile("assets.zip", &size);
 * SDL_PhysFS_MountFromMemory(data, size, "assets.zip", "assets", false);
 * // ... use the mounted files ...
 * SDL_PhysFS_Unmount("assets.zip");
 * SDL_free(data);               // Only safe once it is unmounted.
 * @endcode
 *
 * With freeOnUnmount, PhysFS takes ownership of fileData once the mount
 * succeeds, and frees it with SDL_free() when it is unmounted, so the buffer
 * must have come from SDL_malloc(), such as from SDL_LoadFile(). Unlike the
 * closeio parameter of SDL_PhysFS_MountFromIO(), a failed mount never frees
 * fileData, which stays with the caller, who can still use it another way.
 *
 * @code
 * size_t size;
 * void* data = SDL_LoadFile("assets.zip", &size);
 * if (!SDL_PhysFS_MountFromMemory(data, size, "assets.zip", "assets", true)) {
 *     SDL_free(data);           // Still ours, as the mount failed.
 * }
 * // ... use the mounted files ...
 * SDL_PhysFS_Unmount("assets.zip"); // Frees data.
 * @endcode
 *
 * @param fileData The archive data as a file buffer. Must stay valid until the
 *                 archive is unmounted.
 * @param dataSize The size of the file buffer.
 * @param newDir Filename that can represent this stream.
 * @param mountPoint The location in the tree that the archive will be mounted.
 * @param freeOnUnmount If true, PhysFS frees fileData with SDL_free() when it
 *                      is unmounted. Only applies when the mount succeeds.
 *
 * @return true on success, false otherwise, including when newDir is already
 *         mounted.
 *
 * @see SDL_PhysFS_Mount()
 * @see SDL_PhysFS_MountFromIO()
 * @see SDL_PhysFS_Unmount()
 */
bool SDL_PhysFS_MountFromMemory(const unsigned char *fileData, size_t dataSize, const char* newDir, const char* mountPoint, bool freeOnUnmount) {
    if (dataSize == 0) {
        SDL_SetError("SDL_PhysFS_MountFromMemory: Cannot mount a data size of 0");
        return false;
    }

    // PhysFS silently ignores mounting a newDir that is already mounted, which
    // would never free the buffer.
    if (newDir != NULL && PHYSFS_getMountPoint(newDir) != NULL) {
        SDL_SetError("SDL_PhysFS_MountFromMemory: '%s' is already mounted", newDir);
        return false;
    }

    // PhysFS only calls the free function once the mount has succeeded.
    if (PHYSFS_mountMemory(fileData, (PHYSFS_uint64)dataSize, freeOnUnmount ? SDL_free : NULL, newDir, mountPoint, 1) == 0) {
        SDL_PhysFS_ReportError("Failed to mount internal memory");
        return false;
    }

    return true;
}

/**
 * Mounts the given IOStream as a mount point in PhysFS.
 *
 * The stream is read into a buffer that PhysFS then owns and frees on unmount,
 * so unlike SDL_PhysFS_MountFromMemory() there is nothing for the caller to
 * keep alive or free afterwards.
 *
 * @param src The IOStream to mount.
 * @param newDir Filename that can represent this stream.
 * @param mountPoint The location in the tree that the archive will be mounted.
 * @param closeio if true, calls SDL_CloseIO() on src before returning, even in the case of an error.
 *
 * @return true on success, false otherwise, including when newDir is already
 *         mounted.
 *
 * @see SDL_PhysFS_Mount()
 */
bool SDL_PhysFS_MountFromIO(SDL_IOStream* src, const char* newDir, const char* mountPoint, bool closeio) {
    if (src == NULL || newDir == NULL) {
        if (src != NULL && closeio) {
            SDL_CloseIO(src);
        }
        return SDL_InvalidParamError("src or newDir");
    }

    // PhysFS silently ignores mounting a newDir that is already mounted, which
    // would leak the loaded buffer.
    if (PHYSFS_getMountPoint(newDir) != NULL) {
        if (closeio) {
            SDL_CloseIO(src);
        }
        SDL_SetError("SDL_PhysFS_MountFromIO: '%s' is already mounted", newDir);
        return false;
    }

    size_t dataSize = 0;
    void* fileData = SDL_LoadFile_IO(src, &dataSize, closeio);
    if (fileData == NULL) {
        return false;
    }

    if (dataSize == 0) {
        SDL_free(fileData);
        SDL_SetError("SDL_PhysFS_MountFromIO: Cannot mount a data size of 0");
        return false;
    }

    // PhysFS owns the buffer, and frees it with SDL_free() on unmount.
    if (PHYSFS_mountMemory(fileData, (PHYSFS_uint64)dataSize, SDL_free, newDir, mountPoint, 1) == 0) {
        SDL_free(fileData);
        SDL_PhysFS_ReportError("Failed to mount IOStream data");
        return false;
    }

    return true;
}

/**
 * Unmounts the given directory or archive.
 *
 * @param oldDir The directory that was supplied to MountPhysFS's newDir.
 *
 * @return true on success, false otherwise.
 *
 * @see SDL_PhysFS_Mount()
 */
bool SDL_PhysFS_Unmount(const char* oldDir) {
    if (PHYSFS_unmount(oldDir) == 0) {
        SDL_PhysFS_ReportError("Failed to unmount old directory");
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
static void SDL_PhysFS_IOError(const char* description, int line, SDL_IOStatus* status) {
    const PHYSFS_ErrorCode err = PHYSFS_getLastErrorCode();
    SDL_IOStatus result = SDL_IO_STATUS_ERROR;
    if (err == PHYSFS_ERR_OK) {
        // PhysFS did not report why, so do not append its "no error" string.
        SDL_SetError("SDL_PhysFS.h:%d: %s", line, description);
    }
    else {
        SDL_SetError("SDL_PhysFS.h:%d: %s (%s)", line, description, PHYSFS_getErrorByCode(err));
        result = SDL_PhysFS_IOStatus((int)err);
    }

    if (status != NULL) {
        *status = result;
    }
}

/**
 * Reports a SDL_IOStream callback being given a NULL PHYSFS_File.
 *
 * @internal
 */
static void SDL_PhysFS_IOInvalidHandle(SDL_IOStatus* status) {
    SDL_InvalidParamError("userdata");
    if (status != NULL) {
        *status = SDL_IO_STATUS_ERROR;
    }
}

/**
 * SDL_IOStream callback: size.
 *
 * @internal
 */
static Sint64 SDLCALL SDL_PhysFS_GetIOSize(void *userdata) {
    PHYSFS_File *handle = (PHYSFS_File *)userdata;
    PHYSFS_sint64 len;

    if (handle == NULL) {
        SDL_PhysFS_IOInvalidHandle(NULL);
        return -1;
    }

    len = PHYSFS_fileLength(handle);
    if (len < 0) {
        SDL_PhysFS_IOError("Cannot determine file size", __LINE__, NULL);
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
    PHYSFS_File *handle = (PHYSFS_File *)userdata;
    PHYSFS_sint64 pos = 0;

    if (handle == NULL) {
        SDL_PhysFS_IOInvalidHandle(NULL);
        return -1;
    }

    if (whence == SDL_IO_SEEK_SET) {
        pos = (PHYSFS_sint64) offset;
    }
    else if (whence == SDL_IO_SEEK_CUR) {
        const PHYSFS_sint64 current = PHYSFS_tell(handle);
        if (current < 0) {
            SDL_PhysFS_IOError("Cannot find position in file", __LINE__, NULL);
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
            SDL_PhysFS_IOError("Cannot find end of file", __LINE__, NULL);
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
        SDL_PhysFS_IOError("Failed to seek in file", __LINE__, NULL);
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
    PHYSFS_File *handle = (PHYSFS_File *)userdata;
    PHYSFS_sint64 rc;

    if (handle == NULL) {
        SDL_PhysFS_IOInvalidHandle(status);
        return 0;
    }

    rc = PHYSFS_readBytes(handle, ptr, (PHYSFS_uint64)size);
    if (rc < 0) {
        SDL_PhysFS_IOError("Failed to read file", __LINE__, status);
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
            SDL_PhysFS_IOError("Failed to read file", __LINE__, status);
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
    PHYSFS_File *handle = (PHYSFS_File *)userdata;
    PHYSFS_sint64 wc;

    if (handle == NULL) {
        SDL_PhysFS_IOInvalidHandle(status);
        return 0;
    }

    wc = PHYSFS_writeBytes(handle, ptr, (PHYSFS_uint64)size);
    if (wc < 0 || (PHYSFS_uint64)wc < (PHYSFS_uint64)size) {
        // PhysFS only writes fewer bytes than asked for when something failed.
        SDL_PhysFS_IOError("Failed to write file", __LINE__, status);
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
    PHYSFS_File* handle = (PHYSFS_File *)userdata;
    if (handle == NULL) {
        SDL_PhysFS_IOInvalidHandle(status);
        return false;
    }

    if (PHYSFS_flush(handle) != 0) {
        return true;
    }

    SDL_PhysFS_IOError("Failed to flush file", __LINE__, status);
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
 * @internal
 */
static bool SDLCALL SDL_PhysFS_CloseIO(void *userdata) {
    PHYSFS_File *handle = (PHYSFS_File *)userdata;

    if (handle == NULL) {
        SDL_PhysFS_IOInvalidHandle(NULL);
        return false;
    }

    // PHYSFS_close() flushes too, but flushing first reports a failed write of
    // buffered data as such, rather than as a failed close.
    if (!PHYSFS_flush(handle)) {
        SDL_PhysFS_IOError("Failed to flush file", __LINE__, NULL);
        return false;
    }

    if (!PHYSFS_close(handle)) {
        SDL_PhysFS_IOError("Failed to close file", __LINE__, NULL);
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
 * @param handle The PhysFS file handle to wrap.
 *
 * @return The SDL_IOStream*, or NULL on failure. Use SDL_GetError() for details. On failure, the caller keeps ownership of the handle, and must close it with PHYSFS_close().
 */
SDL_PHYSFS_DEF SDL_IOStream *SDL_PhysFS_OpenIO(PHYSFS_File *handle) {
    if (handle == NULL) {
        SDL_InvalidParamError("handle");
        return NULL;
    }

    SDL_IOStreamInterface iface;
    SDL_INIT_INTERFACE(&iface);
    iface.size = SDL_PhysFS_GetIOSize;
    iface.seek  = SDL_PhysFS_SeekIO;
    iface.read  = SDL_PhysFS_ReadIO;
    iface.write = SDL_PhysFS_WriteIO;
    iface.flush = SDL_PhysFS_FlushIO;
    iface.close = SDL_PhysFS_CloseIO;
    return SDL_OpenIO(&iface, (void*)handle);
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
 * As with SDL_PhysFS_WriteFile(), files are written relative to the write
 * directory, while files are read through the search path.
 *
 * @code
 * SDL_IOStream* io = SDL_PhysFS_IOFromFile("log.txt", "a");
 * SDL_IOprintf(io, "Started\n");
 * SDL_CloseIO(io);
 * @endcode
 *
 * @param filename The filename to open.
 * @param mode A string of "r", "w" or "a", optionally followed by "b", or
 *             NULL to read.
 *
 * @return The resulting SDL_IOStream*, which must be freed with SDL_CloseIO() afterwards. NULL on failure, use SDL_GetError() to see details.
 *
 * @see SDL_PhysFS_SetWriteDir()
 * @see https://wiki.libsdl.org/SDL3/SDL_IOFromFile
 */
SDL_IOStream* SDL_PhysFS_IOFromFile(const char* filename, const char* mode) {
    if (filename == NULL) {
        SDL_InvalidParamError("filename");
        return NULL;
    }
    if (mode == NULL) {
        mode = "rb";
    }
    if ((mode[0] != 'r' && mode[0] != 'w' && mode[0] != 'a')) {
        SDL_InvalidParamError("mode");
        return NULL;
    }
    for (const char* flag = mode + 1; *flag != '\0'; flag++) {
        if (*flag == '+') {
            SDL_SetError("SDL_PhysFS_IOFromFile: PhysFS cannot open '%s' for reading and writing at once", filename);
            return NULL;
        }
        if (*flag != 'b') {
            SDL_InvalidParamError("mode");
            return NULL;
        }
    }

    PHYSFS_File* handle = NULL;
    if (mode[0] == 'r') {
        handle = PHYSFS_openRead(filename);
        if (handle == NULL) {
            SDL_PhysFS_ReportError("Failed to open file for reading");
            return NULL;
        }
    }
    else if (mode[0] == 'w') {
        handle = PHYSFS_openWrite(filename);
        if (handle == NULL) {
            SDL_PhysFS_ReportError("Failed to open file for writing");
            return NULL;
        }
    }
    else {
        handle = PHYSFS_openAppend(filename);
        if (handle == NULL) {
            SDL_PhysFS_ReportError("Failed to open file for appending");
            return NULL;
        }
    }

    SDL_IOStream* io = SDL_PhysFS_OpenIO(handle);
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
 * @param filename The filename to load.
 *
 * @return The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface* SDL_PhysFS_LoadBMP(const char* filename) {
    SDL_IOStream* io = SDL_PhysFS_IOFromFile(filename, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadBMP_IO(io, 1);
}

/**
 * Loads a JPG file from PhysFS.
 *
 * @param filename The filename of the JPG file to load.
 *
 * @return The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface* SDL_PhysFS_LoadJPG(const char* filename) {
#if SDL_VERSION_ATLEAST(3, 6, 0)
    SDL_IOStream* io = SDL_PhysFS_IOFromFile(filename, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadJPG_IO(io, true);
#else
    (void)filename;
    SDL_SetError("SDL_PhysFS_LoadJPG requires SDL 3.6.0 or newer");
    return NULL;
#endif
}

/**
 * Loads a PNG file from PhysFS.
 *
 * @param filename The filename of the PNG file to load.
 *
 * @return The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface* SDL_PhysFS_LoadPNG(const char* filename) {
#if SDL_VERSION_ATLEAST(3, 4, 0)
    SDL_IOStream* io = SDL_PhysFS_IOFromFile(filename, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadPNG_IO(io, 1);
#else
    (void)filename;
    SDL_SetError("SDL_PhysFS_LoadPNG requires SDL 3.4.0 or newer");
    return NULL;
#endif
}

/**
 * Loads a surface from any supported image format through PhysFS.
 *
 * @param filename The filename of the image file to load.
 *
 * @return The SDL_Surface, or NULL on failure, use SDL_GetError() for details.
 */
SDL_Surface* SDL_PhysFS_LoadSurface(const char* filename) {
#if SDL_VERSION_ATLEAST(3, 4, 0)
    SDL_IOStream* io = SDL_PhysFS_IOFromFile(filename, NULL);
    if (io == NULL) {
        return NULL;
    }

    return SDL_LoadSurface_IO(io, true);
#else
    (void)filename;
    SDL_SetError("SDL_PhysFS_LoadSurface requires SDL 3.4.0 or newer");
    return NULL;
#endif
}

/**
 * Loads a wav file from PhysFS.
 *
 * @param filename The filename of the wav file to load.
 *
 * @return True or false depending on if loading was successful. Use SDL_GetError() for details of the failure.
 */
bool SDL_PhysFS_LoadWAV(const char* filename, SDL_AudioSpec * spec, Uint8 ** audio_buf, Uint32 * audio_len) {
    SDL_IOStream* io = SDL_PhysFS_IOFromFile(filename, NULL);
    if (io == NULL) {
        return false;
    }

    return SDL_LoadWAV_IO(io, 1, spec, audio_buf, audio_len);
}

/**
 * Loads all the file data from a given filename.
 *
 * The returned buffer always has a null terminator written one byte past
 * datasize, so text files can be used as a C string directly.
 *
 * Either the whole file is returned or the call fails: if the file turns out to
 * hold less data than its reported length, as happens with a truncated or
 * corrupt archive, this fails rather than returning a partial buffer.
 *
 * @param filename The name of the file to load.
 * @param datasize Where to put the resulting size of the file.
 *
 * @return A new memory buffer containing all the data from the file. NULL on failure, use SDL_GetError() for details.
 */
void* SDL_PhysFS_LoadFile(const char* filename, size_t *datasize) {
    if (filename == NULL) {
        SDL_InvalidParamError("filename");
        return NULL;
    }

    PHYSFS_File* handle = PHYSFS_openRead(filename);
    if (handle == NULL) {
        SDL_PhysFS_ReportError("Failed to load file");
        if (datasize != NULL) {
            *datasize = 0;
        }
        return NULL;
    }

    // Check to see how large the file is.
    PHYSFS_sint64 size = PHYSFS_fileLength(handle);
    if (size < 0) {
        SDL_PhysFS_ReportError("Cannot determine file size");
        if (datasize != NULL) {
            *datasize = 0;
        }
        PHYSFS_close(handle);
        return NULL;
    }

    // Existing empty files get an empty null-terminated buffer.
    if (size == 0) {
        PHYSFS_close(handle);
        void* empty = SDL_malloc(1);
        if (empty == NULL) {
            SDL_OutOfMemory();
            if (datasize != NULL) {
                *datasize = 0;
            }
            return NULL;
        }
        ((char*)empty)[0] = '\0';
        if (datasize != NULL) {
            *datasize = 0;
        }
        return empty;
    }

    // The file, plus the null terminator, has to fit in a size_t. On 32-bit
    // platforms a file of 4GB or more would otherwise wrap around to a small
    // allocation, which the read below would then overflow.
    if ((PHYSFS_uint64)size >= SDL_SIZE_MAX) {
        SDL_SetError("SDL_PhysFS_LoadFile: '%s' is too large to load into memory", filename);
        if (datasize != NULL) {
            *datasize = 0;
        }
        PHYSFS_close(handle);
        return NULL;
    }

    // Read the file, with an extra byte for null termination.
    void* buffer = SDL_malloc((size_t)size + 1);
    if (buffer == NULL) {
        SDL_OutOfMemory();
        if (datasize != NULL) {
            *datasize = 0;
        }
        PHYSFS_close(handle);
        return NULL;
    }
    // Keep reading until the buffer is full. A single PHYSFS_readBytes() call
    // is not guaranteed to return everything that was asked for, so a short
    // read is only a failure once it stops making progress.
    PHYSFS_sint64 read = 0;
    while (read < size) {
        PHYSFS_sint64 bytes = PHYSFS_readBytes(handle, (char*)buffer + read, (PHYSFS_uint64)(size - read));
        if (bytes <= 0) {
            if (datasize != NULL) {
                *datasize = 0;
            }
            SDL_free(buffer);
            if (bytes < 0) {
                SDL_PhysFS_ReportError("Failed to read bytes from file");
            }
            else {
                // The file claimed to be longer than the data behind it, which
                // means a truncated or corrupt archive.
                SDL_SetError("SDL_PhysFS_LoadFile: Unexpected end of '%s' after %" SDL_PRIs64 " of %" SDL_PRIs64 " bytes",
                    filename, (Sint64)read, (Sint64)size);
            }
            PHYSFS_close(handle);
            return NULL;
        }

        read += bytes;
    }
    ((char*)buffer)[read] = '\0';

    // Close the file handle, and return the bytes read and the buffer.
    PHYSFS_close(handle);
    if (datasize != NULL) {
        *datasize = (size_t)read;
    }

    return buffer;
}

/**
 * Writes a data buffer to the given file. Symmetric counterpart to SDL_PhysFS_LoadFile().
 *
 * Writing always replaces the file, so a size of 0 creates an empty file, or
 * truncates an existing one. This mirrors SDL_PhysFS_LoadFile(), which reads
 * empty files back successfully.
 *
 * Note that a size of 0 makes the return value ambiguous on its own, since
 * there are no bytes to report: both success and failure return 0. Check
 * SDL_PhysFS_Exists() if an empty write needs to be told apart from a failure.
 *
 * @param file The filename to write to in the write directory.
 * @param buffer The data to write. May be NULL only when size is 0.
 * @param size The number of bytes to write. 0 writes an empty file.
 *
 * If the file cannot be closed, such as when its final flush fails, the write
 * has failed, and 0 is returned. PhysFS then keeps the file open until
 * SDL_PhysFS_Quit().
 *
 * @return The number of bytes written, or 0 on failure. Use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_LoadFile()
 * @see SDL_PhysFS_SetWriteDir()
 */
size_t SDL_PhysFS_WriteFile(const char* file, const void* buffer, size_t size) {
    if (file == NULL) {
        SDL_InvalidParamError("file");
        return 0;
    }

    if (buffer == NULL && size > 0) {
        SDL_InvalidParamError("buffer");
        return 0;
    }

    PHYSFS_File* handle = PHYSFS_openWrite(file);
    if (handle == NULL) {
        SDL_PhysFS_ReportError("Failed to open file for writing");
        return 0;
    }

    // Opening for writing has already truncated the file, so an empty write has
    // nothing left to do.
    if (size == 0) {
        if (!PHYSFS_close(handle)) {
            SDL_PhysFS_ReportError("Failed to close file");
        }

        return 0;
    }

    // PhysFS only writes fewer bytes than asked for when something failed.
    PHYSFS_sint64 bytesWritten = PHYSFS_writeBytes(handle, buffer, (PHYSFS_uint64)size);
    if (bytesWritten < 0 || (PHYSFS_uint64)bytesWritten < (PHYSFS_uint64)size) {
        SDL_PhysFS_ReportError("Failed to write data to file");
        PHYSFS_close(handle);
        return 0;
    }

    // Closing flushes the data out, so the write has only succeeded once the
    // handle is closed.
    if (!PHYSFS_close(handle)) {
        SDL_PhysFS_ReportError("Failed to close file");
        return 0;
    }

    return (size_t)bytesWritten;
}

/**
 * Sets the directory where PhysFS will write files.
 *
 * @return true on success, false otherwise.
 *
 * @see SDL_PhysFS_WriteFile()
 */
bool SDL_PhysFS_SetWriteDir(const char* path) {
    if (PHYSFS_setWriteDir(path) == 0) {
        SDL_PhysFS_ReportError("Failed to set write directory");
        return false;
    }

    return true;
}

/**
 * Gets the current PhysFS write directory.
 *
 * @return The current write directory, or NULL if none is set.
 *
 * @see SDL_PhysFS_SetWriteDir()
 */
const char* SDL_PhysFS_GetWriteDir(void) {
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
 * @return true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_SetWriteDir()
 * @see SDL_PhysFS_RemovePath()
 */
bool SDL_PhysFS_CreateDirectory(const char* path) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }

    if (PHYSFS_mkdir(path) == 0) {
        SDL_PhysFS_ReportError("Failed to create directory");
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
 * @return true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_SetWriteDir()
 * @see SDL_PhysFS_CreateDirectory()
 */
bool SDL_PhysFS_RemovePath(const char* path) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }

    if (PHYSFS_delete(path) == 0) {
        SDL_PhysFS_ReportError("Failed to remove path");
        return false;
    }

    return true;
}

/**
 * Loads a list of files from the given directory.
 *
 * Make sure to unload the list by using SDL_PhysFS_FreeDirectoryFiles().
 *
 * @code
 * char** directoryFiles = SDL_PhysFS_LoadDirectoryFiles("res");
 * int count = 0;
 * for (char** file = directoryFiles; *file != NULL; file++) {
 *     count++;
 * }
 * SDL_PhysFS_FreeDirectoryFiles(directoryFiles);
 * @endcode
 *
 * @return A list of files that were found in the given search path. NULL on failure, use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_FreeDirectoryFiles()
 */
char** SDL_PhysFS_LoadDirectoryFiles(const char *directory) {
    char** files = PHYSFS_enumerateFiles(directory);
    if (files == NULL) {
        SDL_PhysFS_ReportError("Failed to enumerate directory");
    }

    return files;
}

/**
 * State shared between SDL_PhysFS_EnumerateDirectory() and its PhysFS callback.
 *
 * @internal
 */
typedef struct SDL_PhysFS_EnumerateData {
    SDL_EnumerateDirectoryCallback callback;
    void* userdata;
    const char* dirname;
    bool failed;
} SDL_PhysFS_EnumerateData;

/**
 * The callback that will be used for SDL_PhysFS directory enumeration.
 *
 * @internal
 */
static PHYSFS_EnumerateCallbackResult SDL_PhysFS_EnumerateCallback(void* data, const char* origdir, const char* fname) {
    (void)origdir;
    SDL_PhysFS_EnumerateData* enumData = (SDL_PhysFS_EnumerateData*)data;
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
 * @return true on success or if the callback returned SDL_ENUM_SUCCESS, or
 *         false if there was a problem or the callback returned
 *         SDL_ENUM_FAILURE. Use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_LoadDirectoryFiles()
 */
bool SDL_PhysFS_EnumerateDirectory(const char* path, SDL_EnumerateDirectoryCallback callback, void *userdata) {
    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }
    if (callback == NULL) {
        return SDL_InvalidParamError("callback");
    }

    // Give the callback a dirname with a trailing slash, as SDL does.
    char* dirname = NULL;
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
            SDL_PhysFS_ReportError("Failed to enumerate directory");
        }
        result = false;
    }

    SDL_free(dirname);
    return result;
}

/**
 * Unloads a list of directory files.
 *
 * @see SDL_PhysFS_LoadDirectoryFiles()
 */
void SDL_PhysFS_FreeDirectoryFiles(char** files) {
    PHYSFS_freeList(files);
}

/**
 * Determine if a file exists in the search path.
 *
 * @return true if it exists, false otherwise.
 */
bool SDL_PhysFS_Exists(const char* file) {
    if (file == NULL) {
        return SDL_InvalidParamError("file");
    }

    return PHYSFS_exists(file) != 0;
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
 * Unlike SDL_PhysFS_Exists(), this reports whether the path is a file or a
 * directory, which is what makes it possible to recurse through
 * SDL_PhysFS_EnumerateDirectory().
 *
 * @code
 * SDL_PathInfo info;
 * if (SDL_PhysFS_GetPathInfo("res/test.txt", &info)) {
 *     SDL_Log("%s, %" SDL_PRIu64 " bytes",
 *         info.type == SDL_PATHTYPE_DIRECTORY ? "directory" : "file", info.size);
 * }
 * @endcode
 *
 * PhysFS never follows symbolic links, so a symlink is reported as
 * SDL_PATHTYPE_OTHER rather than the type of whatever it points at. Archives
 * that carry no timestamps report 0 for the time fields.
 *
 * @param path The path to query, in platform-independent notation.
 * @param info Where to put the resulting information. May be NULL to only test
 *             whether the path exists.
 *
 * @return true on success, false if the path does not exist or could not be
 *         queried. Use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_Exists()
 * @see SDL_PhysFS_EnumerateDirectory()
 */
bool SDL_PhysFS_GetPathInfo(const char* path, SDL_PathInfo* info) {
    if (info != NULL) {
        SDL_zerop(info);
    }

    if (path == NULL) {
        return SDL_InvalidParamError("path");
    }

    PHYSFS_Stat stat;
    if (PHYSFS_stat(path, &stat) == 0) {
        SDL_PhysFS_ReportError("Failed to query path information");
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
 * SDL_StorageInterface callback: enumerate, for SDL_PhysFS_GlobDirectory().
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_GlobEnumerate(void* userdata, const char* path, SDL_EnumerateDirectoryCallback callback, void* callback_userdata) {
    (void)userdata;
    return SDL_PhysFS_EnumerateDirectory(path, callback, callback_userdata);
}

/**
 * SDL_StorageInterface callback: info, for SDL_PhysFS_GlobDirectory().
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_GlobInfo(void* userdata, const char* path, SDL_PathInfo* info) {
    (void)userdata;
    return SDL_PhysFS_GetPathInfo(path, info);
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
 * @code
 * int count;
 * char** files = SDL_PhysFS_GlobDirectory("assets/sprites", "*.png", 0, &count);
 * for (int i = 0; i < count; i++) {
 *     SDL_Log("%s", files[i]); // "player.png"
 * }
 * SDL_free(files);
 * @endcode
 *
 * @param path The path of the directory to enumerate. "" or NULL is the root.
 * @param pattern The pattern that files in the directory must match. Can be NULL.
 * @param flags SDL_GLOB_* bitflags that affect this search.
 * @param count On return, the number of entries in the returned array. Can be NULL.
 *
 * @return A NULL-terminated array of strings, or NULL on failure. Use
 *         SDL_GetError() for details. This is a single allocation that should
 *         be freed with SDL_free() when it is no longer needed.
 *
 * @see SDL_PhysFS_EnumerateDirectory()
 * @see https://wiki.libsdl.org/SDL3/SDL_GlobDirectory
 */
char** SDL_PhysFS_GlobDirectory(const char* path, const char* pattern, SDL_GlobFlags flags, int* count) {
    if (count != NULL) {
        *count = 0;
    }

    // SDL treats a path of "/" as having a one character prefix to strip from
    // each result, while SDL_PhysFS_EnumerateDirectory() gives the root an
    // empty dirname, so the root is always passed as "".
    if (path == NULL || SDL_strcmp(path, "/") == 0) {
        path = "";
    }

    // SDL's globbing works on any SDL_Storage, so a storage that only knows
    // how to enumerate and query PhysFS gets the exact same matching rules.
    SDL_StorageInterface iface;
    SDL_INIT_INTERFACE(&iface);
    iface.enumerate = SDL_PhysFS_GlobEnumerate;
    iface.info = SDL_PhysFS_GlobInfo;
    SDL_Storage* storage = SDL_OpenStorage(&iface, NULL);
    if (storage == NULL) {
        return NULL;
    }

    char** result = SDL_GlobStorageDirectory(storage, path, pattern, flags, count);
    SDL_CloseStorage(storage);
    return result;
}

/**
 * State shared between SDL_PhysFS_ExtractDirectory() and its callback.
 *
 * @internal
 */
typedef struct SDL_PhysFS_ExtractData {
    const char* dest;
    size_t prefixLength;
} SDL_PhysFS_ExtractData;

/**
 * Copies a file from PhysFS to the real file system, a chunk at a time.
 *
 * @internal
 */
static bool SDL_PhysFS_ExtractFile(const char* source, const char* dest) {
    SDL_IOStream* in = SDL_PhysFS_IOFromFile(source, NULL);
    if (in == NULL) {
        return false;
    }

    SDL_IOStream* out = SDL_IOFromFile(dest, "wb");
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
static SDL_EnumerationResult SDLCALL SDL_PhysFS_ExtractCallback(void* userdata, const char* dirname, const char* fname) {
    SDL_PhysFS_ExtractData* data = (SDL_PhysFS_ExtractData*)userdata;

    char* source = NULL;
    if (SDL_asprintf(&source, "%s%s", dirname, fname) < 0) {
        return SDL_ENUM_FAILURE;
    }

    // PhysFS never hands out ".." or absolute paths, so the destination always
    // stays inside the directory being extracted to.
    char* dest = NULL;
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
 * @code
 * SDL_PhysFS_Mount("game.zip", "game");
 * SDL_PhysFS_ExtractDirectory("game", "/tmp/game");
 * @endcode
 *
 * Files are streamed rather than loaded into memory whole, so large files are
 * fine. On failure, whatever was extracted before the failure is left behind,
 * for the caller to clean up.
 *
 * @param path The directory in PhysFS to extract. "" or "/" is the root.
 * @param dest The directory on the real file system to extract into.
 *
 * @return true on success, false otherwise. Use SDL_GetError() for details.
 *
 * @see SDL_PhysFS_EnumerateDirectory()
 */
bool SDL_PhysFS_ExtractDirectory(const char* path, const char* dest) {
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
    char* destDir = NULL;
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
static bool SDLCALL SDL_PhysFS_StorageReady(void* userdata) {
    (void)userdata;
    return PHYSFS_isInit() != 0;
}

/**
 * SDL_StorageInterface callback: enumerate.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageEnumerate(void* userdata, const char* path, SDL_EnumerateDirectoryCallback callback, void* callback_userdata) {
    (void)userdata;
    return SDL_PhysFS_EnumerateDirectory(path, callback, callback_userdata);
}

/**
 * SDL_StorageInterface callback: info.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageInfo(void* userdata, const char* path, SDL_PathInfo* info) {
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
static bool SDLCALL SDL_PhysFS_StorageReadFile(void* userdata, const char* path, void* destination, Uint64 length) {
    (void)userdata;

    PHYSFS_File* handle = PHYSFS_openRead(path);
    if (handle == NULL) {
        SDL_PhysFS_ReportError("Failed to open file for reading");
        return false;
    }

    const PHYSFS_sint64 size = PHYSFS_fileLength(handle);
    if (size < 0) {
        SDL_PhysFS_ReportError("Cannot determine file size");
        PHYSFS_close(handle);
        return false;
    }

    if ((Uint64)size != length) {
        PHYSFS_close(handle);
        return SDL_SetError("SDL_PhysFS_StorageReadFile: File length did not exactly match the destination length");
    }

    // A single PHYSFS_readBytes() call is not guaranteed to return everything
    // that was asked for, so keep reading until the buffer is full.
    Uint64 read = 0;
    while (read < length) {
        const PHYSFS_sint64 bytes = PHYSFS_readBytes(handle, (char*)destination + read, length - read);
        if (bytes <= 0) {
            if (bytes < 0) {
                SDL_PhysFS_ReportError("Failed to read bytes from file");
            }
            else {
                SDL_SetError("SDL_PhysFS_StorageReadFile: Unexpected end of '%s'", path);
            }
            PHYSFS_close(handle);
            return false;
        }

        read += (Uint64)bytes;
    }

    PHYSFS_close(handle);
    return true;
}

/**
 * Writes a whole buffer to a file in the write directory.
 *
 * Unlike SDL_PhysFS_WriteFile(), this tells an empty write apart from a failed
 * one.
 *
 * @internal
 */
static bool SDL_PhysFS_StorageWrite(const char* path, const void* source, Uint64 length) {
    PHYSFS_File* handle = PHYSFS_openWrite(path);
    if (handle == NULL) {
        SDL_PhysFS_ReportError("Failed to open file for writing");
        return false;
    }

    // PhysFS only writes fewer bytes than asked for when something failed.
    if (length > 0) {
        const PHYSFS_sint64 written = PHYSFS_writeBytes(handle, source, length);
        if (written < 0 || (Uint64)written < length) {
            SDL_PhysFS_ReportError("Failed to write data to file");
            PHYSFS_close(handle);
            return false;
        }
    }

    // Closing flushes the data out, so the write has only succeeded once the
    // handle is closed.
    if (!PHYSFS_close(handle)) {
        SDL_PhysFS_ReportError("Failed to close file");
        return false;
    }

    return true;
}

/**
 * SDL_StorageInterface callback: write_file.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageWriteFile(void* userdata, const char* path, const void* source, Uint64 length) {
    (void)userdata;
    return SDL_PhysFS_StorageWrite(path, source, length);
}

/**
 * SDL_StorageInterface callback: mkdir.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageMkdir(void* userdata, const char* path) {
    (void)userdata;
    return SDL_PhysFS_CreateDirectory(path);
}

/**
 * SDL_StorageInterface callback: remove.
 *
 * @internal
 */
static bool SDLCALL SDL_PhysFS_StorageRemove(void* userdata, const char* path) {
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
static bool SDLCALL SDL_PhysFS_StorageCopy(void* userdata, const char* oldpath, const char* newpath) {
    (void)userdata;

    size_t size = 0;
    void* data = SDL_PhysFS_LoadFile(oldpath, &size);
    if (data == NULL) {
        return false;
    }

    const bool result = SDL_PhysFS_StorageWrite(newpath, data, size);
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
 * @code
 * SDL_PhysFS_Mount("assets.zip", "assets");
 * SDL_Storage* storage = SDL_PhysFS_OpenStorage();
 * Uint64 size;
 * if (SDL_GetStorageFileSize(storage, "assets/level1.dat", &size)) {
 *     void* data = SDL_malloc(size);
 *     SDL_ReadStorageFile(storage, "assets/level1.dat", data, size);
 *     // ...
 *     SDL_free(data);
 * }
 * SDL_CloseStorage(storage);
 * @endcode
 *
 * Reading, enumerating and querying paths all go through the PhysFS search
 * path. Writing, creating directories and removing paths go to the PhysFS write
 * directory, as they do in PhysFS itself, so a file written as "save.dat" is
 * read back through wherever the write directory is mounted, such as
 * "pref/save.dat" with SDL_PhysFS_InitEx(). SDL_CopyStorageFile() reads its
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
 * @return The SDL_Storage*, or NULL on failure. Use SDL_GetError() for details.
 *
 * @see https://wiki.libsdl.org/SDL3/CategoryStorage
 */
SDL_Storage* SDL_PhysFS_OpenStorage(void) {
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
 * @param filename The file to look for, in platform-independent notation.
 *
 * @return The newDir that the file was mounted from, as given to
 *         SDL_PhysFS_Mount(), or NULL if it is not in the search path. Use
 *         SDL_GetError() for details. The string is owned by PhysFS, and stays
 *         valid until that directory is unmounted.
 *
 * @see SDL_PhysFS_MountEx()
 * @see SDL_PhysFS_GetSearchPath()
 */
const char* SDL_PhysFS_GetRealDir(const char* filename) {
    if (filename == NULL) {
        SDL_InvalidParamError("filename");
        return NULL;
    }

    const char* dir = PHYSFS_getRealDir(filename);
    if (dir == NULL) {
        // Depending on the mounts it searched, PhysFS reports a missing file as
        // either not found or no error at all.
        const PHYSFS_ErrorCode err = PHYSFS_getLastErrorCode();
        if (err == PHYSFS_ERR_OK || err == PHYSFS_ERR_NOT_FOUND) {
            SDL_SetError("SDL_PhysFS_GetRealDir: '%s' was not found in the search path", filename);
        }
        else {
            SDL_SetError("SDL_PhysFS_GetRealDir: Failed to find '%s' (%s)", filename, PHYSFS_getErrorByCode(err));
        }
    }

    return dir;
}

/**
 * Gets where a mounted directory or archive is mounted in the tree.
 *
 * @param dir The newDir that was given to SDL_PhysFS_Mount().
 *
 * @return The mount point, which always ends with a "/", or "/" for the root.
 *         NULL if dir is not mounted. Use SDL_GetError() for details. The
 *         string is owned by PhysFS, and stays valid until dir is unmounted.
 *
 * @see SDL_PhysFS_Mount()
 */
const char* SDL_PhysFS_GetMountPoint(const char* dir) {
    if (dir == NULL) {
        SDL_InvalidParamError("dir");
        return NULL;
    }

    const char* mountPoint = PHYSFS_getMountPoint(dir);
    if (mountPoint == NULL) {
        SDL_PhysFS_ReportError("Failed to find mount point");
    }

    return mountPoint;
}

/**
 * Gets every directory and archive that is mounted, in search path order.
 *
 * Files are read from the first entry in the list that has them.
 *
 * @code
 * char** searchPath = SDL_PhysFS_GetSearchPath();
 * for (char** dir = searchPath; *dir != NULL; dir++) {
 *     SDL_Log("%s is mounted at %s", *dir, SDL_PhysFS_GetMountPoint(*dir));
 * }
 * SDL_PhysFS_FreeDirectoryFiles(searchPath);
 * @endcode
 *
 * @return A NULL-terminated list of the newDir of each mount, or NULL on
 *         failure. Use SDL_GetError() for details. Free it with
 *         SDL_PhysFS_FreeDirectoryFiles().
 *
 * @see SDL_PhysFS_MountEx()
 * @see SDL_PhysFS_FreeDirectoryFiles()
 */
char** SDL_PhysFS_GetSearchPath(void) {
    char** searchPath = PHYSFS_getSearchPath();
    if (searchPath == NULL) {
        SDL_PhysFS_ReportError("Failed to get search path");
    }

    return searchPath;
}

#ifdef __cplusplus
}
#endif

#endif  // SDL_PHYSFS_IMPLEMENTATION_ONCE
#endif  // SDL_PHYSFS_IMPLEMENTATION
