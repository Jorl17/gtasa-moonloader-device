/* Runs the real CreateDevice function of MoonLoader with a stand-in for Direct3D, before and after the change.
 * test_moonloader_device.exe <MoonLoader.asi> */
#define MOONLOADER_DEVICE_TEST
#include "moonloader_device.c"
#include <stdio.h>
#include <stdlib.h>

#define BASE ((uint8_t *)0x10000000)
#define SIZE 0x210000
#define CREATE_DEVICE (BASE + 0x3820)
#define NEW (BASE + 0x13C457)
#define DIRECT3D (*(void ***)(BASE + 0x1D7E1C))
#define ITS_DEVICE (*(void **)(BASE + 0x1D7E18))

static int g_failed, g_device;
static void check(int ok, const char *what) { printf("%s  %s\n", ok ? "ok    " : "FAILED", what); g_failed += !ok; }
static HRESULT WINAPI create_device(void *d3d, UINT a, DWORD t, HWND w, DWORD f, void *p, void **device) {
    (void)d3d; (void)a; (void)t; (void)w; (void)f; (void)p;
    *device = &g_device;
    return 0;
}
static HRESULT call(void **device) {
    typedef HRESULT(WINAPI * Create)(void *, UINT, DWORD, HWND, DWORD, void *, void **);
    ITS_DEVICE = NULL;
    *device = NULL;
    return ((Create)(void *)CREATE_DEVICE)(NULL, 0, 1, NULL, 0, NULL, device);
}

int main(int argc, char **argv) {
    static void *functions[17], **d3d = functions, *d3d_pointer = &d3d, *device;
    if (argc < 2 || VirtualAlloc(BASE, SIZE, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE) != BASE) return 2;
    FILE *f = fopen(argv[1], "rb");
    if (!f) return 2;
    fread(BASE, 1, 0x400, f);
    const IMAGE_NT_HEADERS32 *nt = (void *)(BASE + ((IMAGE_DOS_HEADER *)BASE)->e_lfanew);
    const IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        fseek(f, (long)s[i].PointerToRawData, SEEK_SET);
        fread(BASE + s[i].VirtualAddress, 1, s[i].SizeOfRawData, f);
    }
    fclose(f);
    int32_t offset = (int32_t)((uint8_t *)(void *)malloc - (NEW + 5));
    NEW[0] = 0xE9;
    memcpy(NEW + 1, &offset, 4);
    functions[16] = (void *)create_device;
    DIRECT3D = &d3d_pointer;
    check(call(&device) == 0 && device != &g_device && ITS_DEVICE == &g_device, "MoonLoader gives the game its own object");
    check(!keep_device(BASE), "the change is made");
    check(call(&device) == 0 && device == &g_device, "the game keeps the device");
    check(ITS_DEVICE == &g_device, "MoonLoader still has the device");
    check(keep_device(BASE) != NULL, "the change is not made twice");
    check(keep_device(NULL) != NULL, "nothing happens without MoonLoader");
    printf("%d failed\n", g_failed);
    return g_failed;
}
