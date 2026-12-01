#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include "host_mac_dialog.h"
#include <string.h>

static void ensure_app_ready(void) {
    NSApplication *app = [NSApplication sharedApplication];
    if ([app activationPolicy] == NSApplicationActivationPolicyProhibited) {
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
    }
    [app activateIgnoringOtherApps:YES];
}

int psz_mac_pick_rom_dialog(char *out_path, size_t out_cap) {
    if (!out_path || out_cap == 0) return 0;
    out_path[0] = '\0';
    @autoreleasepool {
        ensure_app_ready();
        NSOpenPanel *panel = [NSOpenPanel openPanel];
        [panel setTitle:@"Phantasy Star Zero — First-Time Setup"];
        [panel setMessage:@"Select your legally obtained Phantasy Star 0 (USA) Nintendo DS ROM (.nds).\n"
                          @"It will be verified and saved in your app data folder so future launches boot directly."];
        [panel setPrompt:@"Select ROM"];
        [panel setCanChooseFiles:YES];
        [panel setCanChooseDirectories:NO];
        [panel setAllowsMultipleSelection:NO];
        UTType *ndsType = [UTType typeWithFilenameExtension:@"nds"];
        if (ndsType) {
            [panel setAllowedContentTypes:@[ ndsType ]];
        }
        NSModalResponse resp = [panel runModal];
        if (resp == NSModalResponseOK && [panel URL] != nil) {
            const char *fsPath = [[[panel URL] path] UTF8String];
            if (fsPath && fsPath[0] != '\0') {
                strncpy(out_path, fsPath, out_cap - 1);
                out_path[out_cap - 1] = '\0';
                return 1;
            }
        }
    }
    return 0;
}

void psz_mac_alert_error(const char *title, const char *message) {
    @autoreleasepool {
        ensure_app_ready();
        NSAlert *alert = [[NSAlert alloc] init];
        [alert setAlertStyle:NSAlertStyleWarning];
        [alert setMessageText:title ? [NSString stringWithUTF8String:title] : @"Phantasy Star Zero"];
        [alert setInformativeText:message ? [NSString stringWithUTF8String:message] : @""];
        [alert addButtonWithTitle:@"OK"];
        [alert runModal];
    }
}

int psz_mac_alert_retry(const char *title, const char *message) {
    @autoreleasepool {
        ensure_app_ready();
        NSAlert *alert = [[NSAlert alloc] init];
        [alert setAlertStyle:NSAlertStyleWarning];
        [alert setMessageText:title ? [NSString stringWithUTF8String:title] : @"Invalid ROM"];
        [alert setInformativeText:message ? [NSString stringWithUTF8String:message] : @""];
        [alert addButtonWithTitle:@"Choose Another ROM"];
        [alert addButtonWithTitle:@"Quit"];
        NSModalResponse resp = [alert runModal];
        return (resp == NSAlertFirstButtonReturn) ? 1 : 0;
    }
}
