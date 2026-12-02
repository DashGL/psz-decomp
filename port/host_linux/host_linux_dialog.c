/* Native Linux ROM picker and error alerts for Phantasy Star Zero. */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "host_mac_dialog.h"

static int linux_has_tool(const char *name) {
    const char *path_env = getenv("PATH");
    if (!path_env) return 0;
    char buf[4096];
    snprintf(buf, sizeof(buf), "%s", path_env);
    for (char *dir = strtok(buf, ":"); dir; dir = strtok(NULL, ":")) {
        char cand[1024];
        snprintf(cand, sizeof(cand), "%s/%s", dir, name);
        if (access(cand, X_OK) == 0) return 1;
    }
    return 0;
}

int psz_mac_pick_rom_dialog(char *out_path, size_t out_cap) {
    if (!out_path || out_cap == 0) return 0;
    out_path[0] = '\0';

    const char *tools[] = { "zenity", "kdialog", NULL };
    const char *cmds[] = {
        "zenity --file-selection --title='Select Phantasy Star 0 (USA).nds' --file-filter='Nintendo DS ROM (*.nds) | *.nds' 2>/dev/null",
        "kdialog --getopenfilename . '*.nds|Nintendo DS ROM' --title 'Select Phantasy Star 0 (USA).nds' 2>/dev/null",
        NULL
    };
    int found_picker = 0;
    for (int i = 0; cmds[i]; i++) {
        if (!linux_has_tool(tools[i])) continue;
        found_picker = 1;
        FILE *fp = popen(cmds[i], "r");
        if (!fp) continue;
        char buf[1024];
        if (fgets(buf, sizeof(buf), fp)) {
            size_t len = strlen(buf);
            while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) buf[--len] = '\0';
            int rc = pclose(fp);
            if (rc == 0 && len > 0) {
                snprintf(out_path, out_cap, "%s", buf);
                return 1;
            }
        } else {
            pclose(fp);
        }
        return 0; /* Picker ran and user cancelled */
    }
    if (!found_picker) {
        const char *msg =
            "Could not open a graphical file picker (neither zenity nor kdialog is installed).\n\n"
            "Launch with an explicit ROM path:\n"
            "  ./psz-linux --rom \"/path/to/Phantasy Star 0 (USA).nds\"\n\n"
            "Or install zenity (or kdialog) to use the ROM picker dialog.";
        fprintf(stderr, "[host] ERROR: %s\n", msg);
        psz_mac_alert_error("Phantasy Star Zero — ROM Required", msg);
    }
    return 0;
}

void psz_mac_alert_error(const char *title, const char *message) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING,
                             title ? title : "Phantasy Star Zero",
                             message ? message : "",
                             NULL);
}

int psz_mac_alert_retry(const char *title, const char *message) {
    const SDL_MessageBoxButtonData buttons[2] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Try Again" },
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Cancel" },
    };
    SDL_MessageBoxData data;
    memset(&data, 0, sizeof(data));
    data.flags = SDL_MESSAGEBOX_WARNING;
    data.title = title ? title : "Unsupported ROM";
    data.message = message ? message : "";
    data.numbuttons = 2;
    data.buttons = buttons;
    int btn = 0;
    if (SDL_ShowMessageBox(&data, &btn) == 0 && btn == 1) return 1;
    return 0;
}
