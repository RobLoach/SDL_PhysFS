# SDL_PhysFS

[PhysicsFS](https://github.com/icculus/physfs) is a portable flexible file I/O abstraction library. `SDL_PhysFS` builds upon [PhysFS's physfsrwops.h](https://github.com/icculus/physfs/blob/main/extras/physfsrwops.h) to ease the integration between SDL and PhysFS to load assets from *.zip* files.

Its API follows SDL3's own naming, so `SDL_PhysFS_LoadFile()` works like `SDL_LoadFile()`, `SDL_PhysFS_IOFromFile()` like `SDL_IOFromFile()`, and so on, with files read through PhysFS instead.

## Dependencies

- [SDL](https://github.com/libsdl-org/SDL) 3.x
  - For SDL 2, see the [2.x branch](https://github.com/RobLoach/SDL_PhysFS/tree/2.x)
- [PhysFS](https://github.com/icculus/physfs)

## Example

``` c
#include <SDL3/SDL.h>

#define SDL_PHYSFS_IMPLEMENTATION
#include "SDL_physfs.h"

int main(int argc, char *argv[]) {
    // Initialize PhysFS
    SDL_PhysFS_Init(argv[0]);

    // Mount
    SDL_PhysFS_Mount("assets.zip", "assets", true);

    // Load a surface from assets.zip
    SDL_Surface *dog = SDL_PhysFS_LoadBMP("assets/dog.bmp");

    // Clean up
    SDL_DestroySurface(dog);
    SDL_PhysFS_Quit();
    SDL_Quit();

    return 0;
}
```

## Usage with CMake

`SDL_PhysFS` is a header-only `INTERFACE` library. Pull it in with `add_subdirectory()` or [FetchContent](https://cmake.org/cmake/help/latest/module/FetchContent.html) and link the `SDL_PhysFS` target:

``` cmake
include(FetchContent)
FetchContent_Declare(
    SDL_PhysFS
    GIT_REPOSITORY https://github.com/RobLoach/SDL_PhysFS.git
    GIT_TAG master
)
FetchContent_MakeAvailable(SDL_PhysFS)
# Or: add_subdirectory(path/to/SDL_PhysFS)

target_link_libraries(my_game PRIVATE SDL_PhysFS SDL3::SDL3 PhysFS::PhysFS)
```

The `SDL_PhysFS` target only adds the `include` directory. It does not find or link SDL3 or PhysFS, so your project must provide both itself, for example with `find_package(SDL3)` and PhysFS's `PhysFS::PhysFS` target, and make sure `physfs.h` is on the include path.

When SDL_PhysFS is installed (`cmake --install`), it can be found with `find_package()` instead, which provides the `SDL_PhysFS::SDL_PhysFS` target. That package config does not pull in SDL3 or PhysFS either:

``` cmake
find_package(SDL_PhysFS REQUIRED)
target_link_libraries(my_game PRIVATE SDL_PhysFS::SDL_PhysFS SDL3::SDL3 PhysFS::PhysFS)
```

## Configuration

Define these before including `SDL_physfs.h`:

| Macro | Description |
| --- | --- |
| `SDL_PHYSFS_IMPLEMENTATION` | Define in exactly one source file to compile the implementation there. Every other file includes the header on its own to get just the declarations. Including the header again with it defined in the same file is safe. |
| `SDL_PHYSFS_STATIC` | Declares every function `static`, keeping the whole API private to the single file that defines `SDL_PHYSFS_IMPLEMENTATION`. |
| `SDL_PHYSFS_DEF` | Overrides the storage specifier used on every declaration. Defaults to `extern`, or `static` with `SDL_PHYSFS_STATIC`. |
| `SDL_PHYSFS_PHYSFS_H` | The header the implementation includes for PhysFS. Defaults to `"physfs.h"`, for example `#define SDL_PHYSFS_PHYSFS_H <physfs/physfs.h>`. |

### API

``` c
// Initialization
int SDL_PhysFS_GetVersion(void);
bool SDL_PhysFS_Init(const char *argv0);
bool SDL_PhysFS_Quit(void);
bool SDL_PhysFS_SetError(const char *fmt, ...); // Appends the PhysFS error, returns false

// Mounting
bool SDL_PhysFS_Mount(const char *newdir, const char *mountpoint, bool append);
bool SDL_PhysFS_MountFromMem(const void *mem, size_t size, const char *newdir, const char *mountpoint, bool free_on_unmount);
bool SDL_PhysFS_Mount_IO(SDL_IOStream *src, const char *newdir, const char *mountpoint, bool closeio);
bool SDL_PhysFS_MountPrefPath(const char *org, const char *app, const char *mountpoint);
bool SDL_PhysFS_Unmount(const char *olddir);
const char *SDL_PhysFS_GetMountPoint(const char *dir);
const char *SDL_PhysFS_GetRealDirectory(const char *file);
char **SDL_PhysFS_GetSearchPath(int *count); // Free with SDL_free()

// Reading and writing
SDL_IOStream *SDL_PhysFS_IOFromFile(const char *file, const char *mode); // NULL, "r", "w" or "a"
SDL_IOStream *SDL_PhysFS_IOFromHandle(PHYSFS_File *handle); // Only when physfs.h is included first
void *SDL_PhysFS_LoadFile(const char *file, size_t *datasize); // Free with SDL_free()
bool SDL_PhysFS_SaveFile(const char *file, const void *data, size_t datasize);
SDL_Surface *SDL_PhysFS_LoadBMP(const char *file);
SDL_Surface *SDL_PhysFS_LoadJPG(const char *file);     // SDL 3.6.0+
SDL_Surface *SDL_PhysFS_LoadPNG(const char *file);     // SDL 3.4.0+
SDL_Surface *SDL_PhysFS_LoadSurface(const char *file); // SDL 3.4.0+
bool SDL_PhysFS_LoadWAV(const char *path, SDL_AudioSpec *spec, Uint8 **audio_buf, Uint32 *audio_len);

// File system
bool SDL_PhysFS_SetWriteDirectory(const char *path);
const char *SDL_PhysFS_GetWriteDirectory(void);
bool SDL_PhysFS_CreateDirectory(const char *path);
bool SDL_PhysFS_RemovePath(const char *path);
bool SDL_PhysFS_GetPathInfo(const char *path, SDL_PathInfo *info);
bool SDL_PhysFS_EnumerateDirectory(const char *path, SDL_EnumerateDirectoryCallback callback, void *userdata);
char **SDL_PhysFS_GlobDirectory(const char *path, const char *pattern, SDL_GlobFlags flags, int *count); // Free with SDL_free()
bool SDL_PhysFS_ExtractDirectory(const char *path, const char *dest);
SDL_Storage *SDL_PhysFS_OpenStorage(void); // Close with SDL_CloseStorage()

// Optional Integrations
SDL_Surface *SDL_PhysFS_LoadSVG(const char *file);     // SDL 3.6.0+
int SDL_PhysFS_AddGamepadMappingsFromFile(const char *file);
SDL_Surface *SDL_PhysFS_IMG_Load(const char *file);    // SDL3_image
MIX_Audio *SDL_PhysFS_MIX_LoadAudio(MIX_Mixer *mixer, const char *file, bool predecode); // SDL3_mixer
TTF_Font *SDL_PhysFS_TTF_OpenFont(const char *file, float ptsize); // SDL3_ttf
SDL_Surface *SDL_PhysFS_STBIMG_Load(const char *file); // SDL_stbimage.h
```

To check whether a path exists, call `SDL_PhysFS_GetPathInfo(path, NULL)`, as with `SDL_GetPathInfo()`.

### Optional Integrations

The integration macros only expand when used, so include the matching header (`SDL3_image/SDL_image.h`, `SDL3_mixer/SDL_mixer.h`, `SDL3_ttf/SDL_ttf.h`, or `SDL_stbimage.h`) before calling them.

### Saving files

`SDL_PhysFS_MountPrefPath()` mounts SDL's preferences directory and makes it the write directory, so an app can save files and read them back:

``` c
SDL_PhysFS_Init(argv[0]);
SDL_PhysFS_MountPrefPath("My Company", "My Game", "pref");
SDL_PhysFS_SaveFile("save.dat", data, size);         // Written to the pref path...
void *save = SDL_PhysFS_LoadFile("pref/save.dat", &size); // ...and read back from it.
```

Writes are relative to the write directory, while reads go through the search path, which is why the file is read back through the `pref` mount point.

### SDL_Storage

`SDL_PhysFS_OpenStorage()` opens PhysFS as an [`SDL_Storage`](https://wiki.libsdl.org/SDL3/CategoryStorage), so code written against SDL's storage API can read from anything mounted in PhysFS, archives included:

``` c
SDL_PhysFS_Mount("assets.zip", "assets", true);
SDL_Storage *storage = SDL_PhysFS_OpenStorage();
char **levels = SDL_GlobStorageDirectory(storage, "assets/levels", "*.dat", 0, NULL);
// ...
SDL_free(levels);
SDL_CloseStorage(storage);
```

Reads go through the search path, and writes go to the write directory, as they do in PhysFS itself. PhysFS cannot rename paths or report free space, so `SDL_RenameStoragePath()` and `SDL_GetStorageSpaceRemaining()` are unsupported.

### Layering mounts

Files are read from the first mount in the search path that has them. Mounting with `append` set to `false` adds to the front of the search path instead of the end, which layers a mod or patch over what is already mounted. `SDL_PhysFS_GetRealDirectory()` tells which mount a file comes from:

``` c
SDL_PhysFS_Mount("base.zip", "data", true);
SDL_PhysFS_Mount("mod.zip", "data", false);
SDL_Log("%s", SDL_PhysFS_GetRealDirectory("data/player.png")); // "mod.zip", if it has one
```

### Mounting from memory

`SDL_PhysFS_MountFromMem()` does not copy the buffer it is given. PhysFS reads straight out of it while the archive is mounted, so the buffer has to stay alive until after `SDL_PhysFS_Unmount()`. With `free_on_unmount` set to `false`, free it yourself once it is unmounted:

``` c
size_t size;
void *data = SDL_PhysFS_LoadFile("assets.zip", &size);
SDL_PhysFS_MountFromMem(data, size, "assets.zip", "assets", false);
// ... use the mounted files ...
SDL_PhysFS_Unmount("assets.zip");
SDL_free(data);               // Only safe once it is unmounted.
```

With `free_on_unmount` set to `true`, PhysFS takes the buffer over, and frees it with `SDL_free()` on unmount. If the mount fails, the buffer is left alone, so it is still yours to use or free:

``` c
size_t size;
void *data = SDL_LoadFile("assets.zip", &size);
if (!SDL_PhysFS_MountFromMem(data, size, "assets.zip", "assets", true)) {
    SDL_free(data);           // Still ours, as the mount failed.
}
// ... use the mounted files ...
SDL_PhysFS_Unmount("assets.zip"); // Frees data.
```

`SDL_PhysFS_Mount_IO()` always takes ownership of the data it reads and frees it on unmount, so there is nothing left to clean up.

## Upgrading from 3.x

4.0 renames the API to follow SDL3's naming. The header is now `SDL_physfs.h`, lowercase like `SDL_image.h` and `SDL_ttf.h`.

| 3.x | 4.0 |
| --- | --- |
| `#include "SDL_PhysFS.h"` | `#include "SDL_physfs.h"` |
| `SDL_PhysFS_InitEx(argv[0], org, app)` | `SDL_PhysFS_Init(argv[0])`, then `SDL_PhysFS_MountPrefPath(org, app, "pref")` |
| `SDL_PhysFS_Mount(newdir, mountpoint)` | `SDL_PhysFS_Mount(newdir, mountpoint, true)` |
| `SDL_PhysFS_MountFromMemory(data, size, newdir, mountpoint)` | `SDL_PhysFS_MountFromMem(data, size, newdir, mountpoint, false)` |
| `SDL_PhysFS_MountFromIO(src, newdir, mountpoint, closeio)` | `SDL_PhysFS_Mount_IO(src, newdir, mountpoint, closeio)` |
| `SDL_PhysFS_IOFromFile(file)` | `SDL_PhysFS_IOFromFile(file, NULL)` |
| `SDL_PhysFS_OpenIO(handle)` | `SDL_PhysFS_IOFromHandle(handle)` |
| `SDL_PhysFS_WriteFile(file, data, size)`, returning the size written | `SDL_PhysFS_SaveFile(file, data, size)`, returning `bool` |
| `SDL_PhysFS_SetWriteDir(path)` / `SDL_PhysFS_GetWriteDir()` | `SDL_PhysFS_SetWriteDirectory(path)` / `SDL_PhysFS_GetWriteDirectory()` |
| `SDL_PhysFS_LoadDirectoryFiles(dir)` / `SDL_PhysFS_FreeDirectoryFiles(files)` | `SDL_PhysFS_GlobDirectory(dir, "*", 0, &count)` / `SDL_free(files)` |
| `SDL_PhysFS_Exists(path)` | `SDL_PhysFS_GetPathInfo(path, NULL)` |
| `SDL_PhysFS_AddGamepadMappings(file)` | `SDL_PhysFS_AddGamepadMappingsFromFile(file)` |
| `SDL_PhysFS_IOStatus(error)` | Removed, as it is only used internally |
| `SDL_PhysFS_MIX_LoadAudio(file)`, returning `Mix_Music*` | `SDL_PhysFS_MIX_LoadAudio(mixer, file, predecode)`, returning `MIX_Audio*`, as `MIX_LoadAudio_IO()` does |

`SDL_PhysFS_SaveFile()` returns `true` for an empty file, where `SDL_PhysFS_WriteFile()` returned 0 for both an empty file and a failure.

## License

[zlib](LICENSE)
