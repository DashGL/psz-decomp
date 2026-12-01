#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <stdlib.h>
#include <string.h>
#include "host_mac_dialog.h"

extern int main(int argc, char **argv);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    (void)hInst;
    (void)hPrev;
    (void)lpCmd;
    (void)nShow;
    return main(__argc, __argv);
}

int psz_mac_pick_rom_dialog(char *out_path, size_t out_cap) {
    if (!out_path || out_cap == 0) return 0;
    out_path[0] = '\0';

    char buf[1024];
    buf[0] = '\0';
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = "Nintendo DS ROM (*.nds)\0*.nds\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = buf;
    ofn.nMaxFile = (DWORD)sizeof(buf);
    ofn.lpstrTitle = "Phantasy Star Zero - Select Phantasy Star 0 (USA).nds";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn)) {
        strncpy(out_path, buf, out_cap - 1);
        out_path[out_cap - 1] = '\0';
        return 1;
    }
    return 0;
}

void psz_mac_alert_error(const char *title, const char *message) {
    MessageBoxA(NULL,
                message ? message : "",
                title ? title : "Phantasy Star Zero",
                MB_OK | MB_ICONWARNING);
}

int psz_mac_alert_retry(const char *title, const char *message) {
    int rc = MessageBoxA(NULL,
                         message ? message : "",
                         title ? title : "Unsupported ROM",
                         MB_RETRYCANCEL | MB_ICONWARNING);
    return (rc == IDRETRY) ? 1 : 0;
}
