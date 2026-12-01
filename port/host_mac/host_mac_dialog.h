#ifndef PSZ_HOST_MAC_DIALOG_H
#define PSZ_HOST_MAC_DIALOG_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opens a native macOS file picker asking the user for their legal
 * Phantasy Star 0 (USA).nds ROM. Returns 1 if a file was selected and copies
 * its UTF-8 POSIX path into out_path; returns 0 if cancelled.
 */
int psz_mac_pick_rom_dialog(char *out_path, size_t out_cap);

/* Displays a native macOS error alert with an OK button. */
void psz_mac_alert_error(const char *title, const char *message);

/* Displays a native macOS alert with "Choose Another ROM" (returns 1) and
 * "Quit" (returns 0).
 */
int psz_mac_alert_retry(const char *title, const char *message);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_HOST_MAC_DIALOG_H */
