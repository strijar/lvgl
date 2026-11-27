/* Diagnostic only: isolate SDL/libdbus shutdown from Lacon and its allocator.
 * No arguments reproduces the host SDL_Init leak; --dbus-cleanup pins libdbus
 * until an explicit dbus_shutdown. Not a workaround in the library/application. */
#include <SDL.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
int main(int argc, char **argv)
{
    if(argc > 2 || (argc == 2 && strcmp(argv[1], "--dbus-cleanup"))) return 2;
    void *dbus = NULL;
    void (*shutdown_dbus)(void) = NULL;
    if(argc == 2) {
        dbus = dlopen("libdbus-1.so.3", RTLD_NOW);
        if(!dbus) return 3;
        shutdown_dbus = (void (*)(void))dlsym(dbus, "dbus_shutdown");
        if(!shutdown_dbus) { dlclose(dbus); return 4; }
    }
    int result = SDL_Init(SDL_INIT_VIDEO);
    SDL_Quit();
    if(shutdown_dbus) shutdown_dbus();
    if(dbus) dlclose(dbus);
    if(result) { fprintf(stderr, "SDL_Init failed\n"); return 1; }
    puts("SDL_Init/SDL_Quit completed");
    return 0;
}
