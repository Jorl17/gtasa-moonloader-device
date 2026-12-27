/* AppRecipes.MoonLoaderDevice.asi 1.0.0: leaves the Direct3D device of GTA San Andreas alone when MoonLoader is installed.
 *
 * MoonLoader puts an object of its own in front of the Direct3D 9 device, for scripts that draw on the screen. Proper
 * Shaders turns its upscaler off when the device is not the one of d3d9.dll, and the frame alignment of HDR Output depends
 * on the upscaler.
 *
 * MoonLoader stores the device for itself and then gives its own object to the game. We remove the second step, so the
 * game keeps the device. Scripts still run, because MoonLoader runs them from CGame::Process, but the script events for
 * drawing and for a lost device do not happen. Project Birds uses none of them.
 *
 * AppRecipes.MoonLoaderDevice.log, next to the .asi, contains whether the change was made. */

#include <windows.h>
#include "plugin_log.h"
#include <stdint.h>
#include <string.h>

#define MOONLOADER "MoonLoader.asi"
#define MOONLOADER_BUILD 0x5AF0353Eu /* the time stamp of version 026 */
#define GIVE_OBJECT 0x386Au          /* mov [edi], eax: the object becomes the device of the game */

static const uint8_t EXPECTED[] = {0x89, 0x07, 0x8B, 0xC6, 0x5F, 0x5E}; /* mov [edi], eax; mov eax, esi; pop edi; pop esi */
/* Return NULL when the change was made, or the reason why it was not. */
static const char *keep_device(uint8_t *moonloader) {
    static const uint8_t NOTHING[] = {0x90, 0x90};
    DWORD protection;
    if (!moonloader) return "MoonLoader is not loaded";
    const IMAGE_NT_HEADERS32 *nt = (const IMAGE_NT_HEADERS32 *)(moonloader + ((const IMAGE_DOS_HEADER *)moonloader)->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != MOONLOADER_BUILD) return "MoonLoader is another build";
    uint8_t *code = moonloader + GIVE_OBJECT;
    if (memcmp(code, EXPECTED, sizeof EXPECTED)) return "the code of MoonLoader is not what we expect";
    if (!VirtualProtect(code, sizeof NOTHING, PAGE_EXECUTE_READWRITE, &protection)) return "the code cannot be changed";
    memcpy(code, NOTHING, sizeof NOTHING);
    VirtualProtect(code, sizeof NOTHING, protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), code, sizeof NOTHING);
    return NULL;
}

#ifndef MOONLOADER_DEVICE_TEST
static char g_log[MAX_PATH];

static void log_line(const char *format, ...) {
    va_list args;
    va_start(args, format);
    plugin_log_v(g_log, format, args);
    va_end(args);
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(self);
        DWORD n = GetModuleFileNameA(self, g_log, MAX_PATH);
        char *dot = strrchr(g_log, '.');
        if (!n || n >= MAX_PATH || !dot) return TRUE;
        strcpy(dot, ".log");
        const char *problem = keep_device((uint8_t *)GetModuleHandleA(MOONLOADER));
        if (problem) log_line("1.0.0 off: %s.", problem);
        else log_line("1.0.0 on: %s", *(void *volatile *)0xC97C28 ? "but the game already has a device, so it is too late."
                                                                  : "the game keeps its own device.");
    }
    return TRUE;
}
#endif
