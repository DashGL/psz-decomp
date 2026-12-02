/* Single-Screen Custom Frontend UI for Phantasy Star Zero (psz-godot reference style).
 *
 * Renders clean, modern, controller-first icy-blue chamfered PSZ panels with warm amber
 * selection pills and CC0 PlayStation/Xbox/Switch/Keyboard button prompt bars directly
 * over the live widescreen 3D Eng0 backdrop (Title clouds, Select File/Mode 3D character
 * showcase, Create Character 3D studio) — ZERO Picture-in-Picture!
 *
 * Shared across macOS, Windows, Linux, and PS Vita SDL2 hosts.
 */
#ifndef PSZ_FRONTEND_UI_H
#define PSZ_FRONTEND_UI_H

#include <SDL.h>
#include <stdio.h>
#include <string.h>
#include "psz_frontend_state.h"
#include "psz_prompts.h"

/* Forward declarations from psz_setup_ui.h (included before this header) */
static void psz_ui_draw_text(SDL_Renderer *ren, int x, int y, int scale,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *s);
static int  psz_ui_text_width(const char *s, int scale);

static void fe_fill_rect(SDL_Renderer *ren, int x, int y, int w, int h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_Rect rc = { x, y, w, h };
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_RenderFillRect(ren, &rc);
}

static void fe_draw_rect(SDL_Renderer *ren, int x, int y, int w, int h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_Rect rc = { x, y, w, h };
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_RenderDrawRect(ren, &rc);
}

/* Draw icy-blue PSZ window with subtle scanlines and dark-navy chamfered title ribbon */
static void fe_draw_psz_window(SDL_Renderer *ren, int x, int y, int w, int h,
                               int text_sc, const char *title) {
    /* Soft drop shadow */
    fe_fill_rect(ren, x + 4, y + 5, w, h, 6, 12, 24, 115);
    /* Pale icy-blue PSZ panel (psz_style.gd BG: 0.66, 0.80, 0.91) */
    fe_fill_rect(ren, x, y, w, h, 168, 204, 232, 234);
    /* Subtle PSZ horizontal scanlines */
    SDL_SetRenderDrawColor(ren, 118, 160, 198, 34);
    for (int sy = y + 2; sy < y + h - 2; sy += 4) {
        SDL_RenderDrawLine(ren, x + 2, sy, x + w - 3, sy);
    }
    /* Crisp outer & inner bevel borders */
    fe_draw_rect(ren, x, y, w, h, 96, 134, 168, 255);
    fe_draw_rect(ren, x + 1, y + 1, w - 2, h - 2, 224, 240, 252, 210);

    /* Chamfered dark-navy title ribbon (psz_style.gd TITLE_BG: 0.16, 0.20, 0.28) */
    int rib_h = 24 + text_sc * 6;
    fe_fill_rect(ren, x + 8, y + 8, w - 16, rib_h, 32, 46, 72, 246);
    fe_fill_rect(ren, x + 8, y + 8 + rib_h - 2, w - 16, 2, 56, 189, 248, 220);
    fe_draw_rect(ren, x + 8, y + 8, w - 16, rib_h, 120, 165, 206, 210);
    if (title && title[0]) {
        int tw = psz_ui_text_width(title, text_sc);
        int tx = x + (w - tw) / 2;
        int ty = y + 8 + (rib_h - 7 * text_sc) / 2;
        psz_ui_draw_text(ren, tx + 1, ty + 1, text_sc, 10, 18, 32, 220, title);
        psz_ui_draw_text(ren, tx, ty, text_sc, 244, 250, 255, 255, title);
    }
}

/* Draw PSZ pill row (white-ice unselected, iconic warm amber #F0A121 when selected!) */
static void fe_draw_pill(SDL_Renderer *ren, int x, int y, int w, int h,
                         int selected, int text_sc, const char *left_txt, const char *right_txt,
                         const char *sub_txt) {
    if (selected) {
        /* Iconic PSZ warm amber-orange (#F0A121) + deep orange bevel */
        fe_fill_rect(ren, x, y, w, h, 240, 161, 33, 248);
        fe_fill_rect(ren, x + 2, y + 2, w - 4, h / 3, 252, 198, 92, 95);
        fe_draw_rect(ren, x, y, w, h, 186, 108, 12, 255);
        fe_draw_rect(ren, x + 1, y + 1, w - 2, h - 2, 255, 232, 164, 220);
        /* Bright PSZ selection diamond pip on left */
        int py = y + h / 2;
        fe_fill_rect(ren, x + 8, py - 4, 8, 8, 255, 250, 230, 255);
        fe_draw_rect(ren, x + 8, py - 4, 8, 8, 150, 78, 8, 255);
    } else {
        fe_fill_rect(ren, x, y, w, h, 242, 248, 255, 222);
        fe_draw_rect(ren, x, y, w, h, 134, 166, 196, 220);
    }

    int tx = x + (selected ? 24 : 14);
    int main_y = (sub_txt && sub_txt[0]) ? (y + 6) : (y + (h - 7 * text_sc) / 2);
    if (selected) {
        psz_ui_draw_text(ren, tx + 1, main_y + 1, text_sc, 110, 56, 4, 200, left_txt);
        psz_ui_draw_text(ren, tx, main_y, text_sc, 255, 255, 255, 255, left_txt);
    } else {
        psz_ui_draw_text(ren, tx, main_y, text_sc, 24, 34, 52, 255, left_txt);
    }

    if (right_txt && right_txt[0]) {
        int rw = psz_ui_text_width(right_txt, text_sc);
        int rx = x + w - rw - 12;
        if (selected) {
            psz_ui_draw_text(ren, rx + 1, main_y + 1, text_sc, 110, 56, 4, 200, right_txt);
            psz_ui_draw_text(ren, rx, main_y, text_sc, 255, 252, 240, 255, right_txt);
        } else {
            psz_ui_draw_text(ren, rx, main_y, text_sc, 42, 74, 118, 255, right_txt);
        }
    }

    if (sub_txt && sub_txt[0]) {
        int sub_y = main_y + 7 * text_sc + 5;
        if (selected) {
            psz_ui_draw_text(ren, tx, sub_y, 1, 78, 38, 4, 240, sub_txt);
        } else {
            psz_ui_draw_text(ren, tx, sub_y, 1, 72, 92, 118, 255, sub_txt);
        }
    }
}

typedef struct {
    int         icon;
    const char *label;
} PszHintItem;

/* Draw centered bottom controller hint bar with CC0 PlayStation/Xbox/Switch/Keyboard icons */
static void fe_draw_hint_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                             int plat, const PszHintItem *items, int count) {
    int ic = (vp.h >= 620) ? 24 : 20;
    int tsc = (vp.h >= 720) ? 2 : 1;
    int bar_h = ic + 14;
    int total_w = 18;
    for (int i = 0; i < count; i++) {
        total_w += ic + 6 + psz_ui_text_width(items[i].label, tsc) + 20;
    }
    int bar_w = total_w;
    if (bar_w > vp.w - 24) bar_w = vp.w - 24;
    int bx = vp.x + (vp.w - bar_w) / 2;
    int by = vp.y + vp.h - bar_h - 10;

    fe_fill_rect(ren, bx, by, bar_w, bar_h, 14, 22, 38, 214);
    fe_draw_rect(ren, bx, by, bar_w, bar_h, 96, 152, 204, 210);

    int cx = bx + 14;
    int cy = by + (bar_h - ic) / 2;
    for (int i = 0; i < count; i++) {
        if (cx + ic > bx + bar_w - 8) break;
        SDL_Texture *t = (items[i].icon >= 0 && items[i].icon < 8) ? prompts[plat][items[i].icon] : NULL;
        if (t) {
            SDL_Rect dst = { cx, cy, ic, ic };
            SDL_RenderCopy(ren, t, NULL, &dst);
        }
        cx += ic + 6;
        int ty = by + (bar_h - 7 * tsc) / 2;
        psz_ui_draw_text(ren, cx, ty, tsc, 232, 242, 255, 255, items[i].label);
        cx += psz_ui_text_width(items[i].label, tsc) + 18;
    }
}

/* Render custom psz-godot Single-Screen Frontend UI over the live widescreen 3D Eng0 backdrop.
 * Returns:
 *   0 = not a frontend state (caller falls back to normal gameplay/overlay logic)
 *   1 = custom frontend UI drawn; suppress raw DS sub-screen overlay
 *   2 = custom frontend UI drawn AND request raw transparent DS sub-screen (e.g. Title logo or Name keyboard)
 */
static int psz_draw_single_screen_frontend(SDL_Renderer *ren, SDL_Rect vp,
                                           SDL_Texture *tex_eng1_alpha,
                                           SDL_Texture *prompts[4][8],
                                           int plat, int confirm_south,
                                           const PszFrontendUiState *st) {
    if (!ren || !st) return 0;
    if (st->gs != 0 && st->gs != 3 && st->gs != 9) return 0;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    int ok_ic = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST : PSZ_PROMPT_SOUTH;
    int tsc = (vp.h >= 620) ? 2 : 1;

    /* ---- 1. TITLE SCREEN (GS 0 / ov000) ---- */
    if (st->gs == 0) {
        (void)tex_eng1_alpha;
        /* Custom controlled Single-Screen Title Emblem rendered over the full-bleed widescreen
         * 3D swirling clouds & celestial pillar (zero Eng1 slicing!). */
        const char *main_title = "PHANTASY STAR";
        const char *sub_zero   = "ZERO";
        int tsc_big = (vp.h >= 620) ? 5 : ((vp.h >= 460) ? 4 : 3);
        int zsc     = (vp.h >= 620) ? 3 : 2;
        int tw = psz_ui_text_width(main_title, tsc_big);
        int zw = psz_ui_text_width(sub_zero, zsc);
        int tx0 = vp.x + (vp.w - tw) / 2;
        int ty0 = vp.y + (vp.h * 11) / 100;

        /* Luminous celestial ring accent behind the emblem */
        int bar_w = tw + 52;
        int bar_x = vp.x + (vp.w - bar_w) / 2;
        int bar_y = ty0 + 7 * tsc_big + 10;
        fe_fill_rect(ren, bar_x, bar_y, bar_w, 3, 56, 189, 248, 225);
        fe_fill_rect(ren, bar_x + 24, bar_y - 2, bar_w - 48, 1, 224, 244, 255, 190);

        /* Crisp metallic-ice title typography with deep celestial drop shadow */
        psz_ui_draw_text(ren, tx0 + 3, ty0 + 3, tsc_big, 4, 12, 28, 220, main_title);
        psz_ui_draw_text(ren, tx0, ty0, tsc_big, 238, 248, 255, 255, main_title);
        int zx0 = vp.x + (vp.w - zw) / 2;
        int zy0 = bar_y + 12;
        psz_ui_draw_text(ren, zx0 + 2, zy0 + 2, zsc, 4, 12, 28, 220, sub_zero);
        psz_ui_draw_text(ren, zx0, zy0, zsc, 125, 211, 252, 255, sub_zero);

        /* Blinking gold "PRESS START" prompt (exact psz-godot title_screen.gd cadence!) */
        int blink_gold = ((st->frame_tick / 28) & 1) == 0;
        const char *prompt = "PRESS START";
        int psc = (vp.h >= 540) ? 3 : 2;
        int ic = (vp.h >= 540) ? 28 : 22;
        int pw = psz_ui_text_width(prompt, psc);
        int pill_w = pw + ic + 42;
        int pill_h = ic + 20;
        int px = vp.x + (vp.w - pill_w) / 2;
        int py = vp.y + vp.h - pill_h - 50;

        fe_fill_rect(ren, px, py, pill_w, pill_h, 10, 18, 34, 178);
        fe_draw_rect(ren, px, py, pill_w, pill_h,
                     blink_gold ? 255 : 140, blink_gold ? 204 : 184, blink_gold ? 0 : 228, 220);

        SDL_Texture *tstart = prompts[plat][PSZ_PROMPT_START];
        if (tstart) {
            SDL_Rect idst = { px + 14, py + (pill_h - ic) / 2, ic, ic };
            SDL_RenderCopy(ren, tstart, NULL, &idst);
        }
        int tx = px + 14 + ic + 12;
        int ty = py + (pill_h - 7 * psc) / 2;
        psz_ui_draw_text(ren, tx + 2, ty + 2, psc, 0, 0, 0, 210, prompt);
        psz_ui_draw_text(ren, tx, ty, psc,
                         blink_gold ? 255 : 230, blink_gold ? 204 : 237, blink_gold ? 0 : 243, 255, prompt);

        const char *ver = "PHANTASY STAR ZERO  |  SINGLE-SCREEN EDITION (F1: SETTINGS)";
        int vw = psz_ui_text_width(ver, 1);
        int vx = vp.x + (vp.w - vw) / 2;
        int vy = py + pill_h + 14;
        psz_ui_draw_text(ren, vx + 1, vy + 1, 1, 0, 0, 0, 200, ver);
        psz_ui_draw_text(ren, vx, vy, 1, 196, 212, 230, 220, ver);
        return 1;
    }

    /* Left-side card geometry matching psz-godot-port (leaves unobstructed right side for 3D character!) */
    int margin = (vp.w >= 900) ? 26 : 14;
    int card_w = (vp.w * 42) / 100;
    if (card_w < 290) card_w = 290;
    if (card_w > 460) card_w = 460;
    int card_x = vp.x + margin;
    int card_y = vp.y + margin;
    int card_h = vp.h - margin * 2 - 44;
    if (card_h < 280) card_h = 280;
    int rib_h = 24 + tsc * 6;
    int inner_x = card_x + 12;
    int inner_w = card_w - 24;
    int cur_y = card_y + 14 + rib_h;

    /* ---- 2. SELECT FILE / SELECT MODE (GS 3 / ov014) ---- */
    if (st->gs == 3) {
        if (st->page_id == 0) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "SELECT FILE");
            int row_h = (card_h - rib_h - 60) / 5;
            if (row_h > 62) row_h = 62;
            if (row_h < 38) row_h = 38;

            for (int i = 0; i < 3; i++) {
                const PszFrontendSlot *sl = &st->slots[i];
                char left[48], right[32], sub[64];
                if (sl->occupied) {
                    snprintf(left, sizeof(left), "%d. %s", i + 1, sl->name[0] ? sl->name : "HUNTER");
                    snprintf(right, sizeof(right), "LV %d", sl->level > 0 ? sl->level : 1);
                    snprintf(sub, sizeof(sub), "%s  (%s %s)",
                             psz_class_name_safe(sl->class_id),
                             psz_class_race_safe(sl->class_id),
                             psz_class_arch_safe(sl->class_id));
                } else {
                    snprintf(left, sizeof(left), "%d. NEW CHARACTER", i + 1);
                    right[0] = '\0';
                    snprintf(sub, sizeof(sub), "Empty Save Slot - Create a new Hunter");
                }
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc, left, right, sub);
                cur_y += row_h + 7;
            }
            cur_y += 4;
            int aux_h = (row_h > 44) ? 40 : 34;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, aux_h, st->cursor == 3, tsc, "OPTIONS / VISUAL CHAT", NULL, NULL);
            cur_y += aux_h + 7;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, aux_h, st->cursor == 4, tsc, "RETURN TO TITLE", NULL, NULL);

            const PszHintItem hints[4] = {
                { ok_ic, "SELECT" }, { back_ic, "TITLE" }, { PSZ_PROMPT_L, "ROTATE" }, { PSZ_PROMPT_R, "ROTATE" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (st->page_id == 2) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "SELECT MODE");
            /* Active Character Summary Box */
            int as = (st->active_slot >= 0 && st->active_slot < 3) ? st->active_slot : 0;
            const PszFrontendSlot *sl = &st->slots[as];
            int sum_h = 48;
            fe_fill_rect(ren, inner_x, cur_y, inner_w, sum_h, 232, 242, 252, 224);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, sum_h, 124, 158, 192, 220);
            char hdr_line[64], det_line[80];
            snprintf(hdr_line, sizeof(hdr_line), "%s   LV %d",
                     sl->name[0] ? sl->name : "HUNTER", sl->level > 0 ? sl->level : 1);
            snprintf(det_line, sizeof(det_line), "%s (%s)  |  %d MESETA",
                     psz_class_name_safe(sl->class_id), psz_class_race_safe(sl->class_id), sl->meseta);
            psz_ui_draw_text(ren, inner_x + 12, cur_y + 8, tsc, 20, 32, 54, 255, hdr_line);
            psz_ui_draw_text(ren, inner_x + 12, cur_y + 8 + 7 * tsc + 6, 1, 56, 84, 120, 255, det_line);
            cur_y += sum_h + 10;

            static const char *const k_modes[5] = {
                "STORY MODE", "MULTI-PLAY", "PLAY ALONE / WFC", "DRESSING ROOM", "DELETE CHARACTER"
            };
            static const char *const k_mode_subs[5] = {
                "Single Play - Story & Guild Quests",
                "Online / Wireless Co-op Lobby",
                "Solo Free Field / Wi-Fi Mode",
                "Edit Character Appearance & Voice",
                "Erase This Character Save File"
            };
            int row_h = (card_h - (cur_y - card_y) - 18) / 5 - 6;
            if (row_h > 54) row_h = 54;
            if (row_h < 36) row_h = 36;
            for (int i = 0; i < 5; i++) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                             k_modes[i], NULL, (row_h >= 42) ? k_mode_subs[i] : NULL);
                cur_y += row_h + 6;
            }

            const PszHintItem hints[4] = {
                { ok_ic, "CONFIRM" }, { back_ic, "CHANGE FILE" }, { PSZ_PROMPT_L, "ROTATE" }, { PSZ_PROMPT_R, "ROTATE" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (st->page_id == 1) {
            /* Centered Delete Confirmation Modal */
            int mw = 360, mh = 180;
            int mx = vp.x + (vp.w - mw) / 2;
            int my = vp.y + (vp.h - mh) / 2;
            fe_draw_psz_window(ren, mx, my, mw, mh, tsc, "DELETE CHARACTER?");
            psz_ui_draw_text(ren, mx + 20, my + rib_h + 22, 1, 24, 34, 52, 255, "ERASE THIS CHARACTER PERMANENTLY?");
            fe_draw_pill(ren, mx + 20, my + rib_h + 46, mw - 40, 36, st->cursor == 0, tsc, "YES - DELETE", NULL, NULL);
            fe_draw_pill(ren, mx + 20, my + rib_h + 90, mw - 40, 36, st->cursor != 0, tsc, "NO - CANCEL", NULL, NULL);
            const PszHintItem hints[2] = { { ok_ic, "CONFIRM" }, { back_ic, "CANCEL" } };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }
        return 2; /* Other ov014 sub-pages (e.g. rename keyboard): show transparent DS sub-screen */
    }

    /* ---- 3. CREATE CHARACTER / DRESSING ROOM (GS 9 / ov011) ---- */
    if (st->gs == 9) {
        if (st->page_id == 0) {
            int in_cls = st->sub_cursor; /* 0=Race, 1=Human, 2=CAST, 3=Newman */
            if (in_cls == 0) {
                fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "CREATE CHARACTER - RACE");
                int row_h = 54;
                for (int r = 0; r < 3; r++) {
                    char rtag[24];
                    snprintf(rtag, sizeof(rtag), "%d CLASSES", k_psz_race_class_cnt[r]);
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == r, tsc,
                                 k_psz_race_names[r], rtag, NULL);
                    cur_y += row_h + 8;
                }
                int sel_r = (st->cursor >= 0 && st->cursor < 3) ? st->cursor : 0;
                int info_h = card_y + card_h - cur_y - 14;
                if (info_h > 44) {
                    fe_fill_rect(ren, inner_x, cur_y + 4, inner_w, info_h, 232, 242, 252, 224);
                    fe_draw_rect(ren, inner_x, cur_y + 4, inner_w, info_h, 124, 158, 192, 220);
                    psz_ui_draw_text(ren, inner_x + 10, cur_y + 14, 1, 20, 36, 62, 255, k_psz_race_desc[sel_r]);
                    psz_ui_draw_text(ren, inner_x + 10, cur_y + 32, 1, 56, 92, 138, 255, k_psz_race_perk[sel_r]);
                }
                const PszHintItem hints[2] = { { ok_ic, "NEXT: CLASS" }, { back_ic, "FILE SELECT" } };
                fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            } else {
                int r_idx = (in_cls >= 1 && in_cls <= 3) ? (in_cls - 1) : 0;
                char hdr[48];
                snprintf(hdr, sizeof(hdr), "SELECT CLASS - %s", k_psz_race_names[r_idx]);
                fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, hdr);
                int cnt = k_psz_race_class_cnt[r_idx];
                int row_h = (card_h - rib_h - 36) / cnt - 6;
                if (row_h > 50) row_h = 50;
                if (row_h < 32) row_h = 32;
                for (int i = 0; i < cnt; i++) {
                    int cid = k_psz_race_classes[r_idx][i];
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                                 psz_class_name_safe(cid), psz_class_arch_safe(cid), NULL);
                    cur_y += row_h + 6;
                }
                const PszHintItem hints[2] = { { ok_ic, "NEXT: CUSTOMIZE" }, { back_ic, "RACE SELECT" } };
                fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            }
            return 1;
        }

        if (st->page_id == 1) {
            char hdr[64];
            snprintf(hdr, sizeof(hdr), "%s - %s",
                     st->dressing_room ? "DRESSING ROOM" : "CUSTOMIZE",
                     psz_class_name_safe(st->cc_class_id));
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, hdr);

            int nrows = st->dressing_room ? 6 : 7;
            int row_h = (card_h - rib_h - 34) / nrows - 6;
            if (row_h > 46) row_h = 46;
            if (row_h < 30) row_h = 30;

            static const char *const k_rows[7] = {
                "HEAD / HAIR STYLE", "HAIR COLOR", "COSTUME COLOR",
                "SKIN / SUB COLOR", "VOICE TYPE", "MAG COLOR", "NEXT: ENTER NAME >"
            };
            const int vals[6] = { st->cc_head, st->cc_hair_col, st->cc_costume, st->cc_skin, st->cc_voice, st->cc_mag_col };
            const int maxv[6] = { 3, 2, 4, 2, 8, 4 };
            for (int i = 0; i < nrows; i++) {
                char val_buf[24];
                if (i < 6) {
                    snprintf(val_buf, sizeof(val_buf), "< %d / %d >", (vals[i] % maxv[i]) + 1, maxv[i]);
                } else {
                    val_buf[0] = '\0';
                }
                const char *lbl = (i == 5 && st->dressing_room) ? "SAVE CHANGES >" : k_rows[i];
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                             lbl, (i < 6 && !(i == 5 && st->dressing_room)) ? val_buf : NULL, NULL);
                cur_y += row_h + 6;
            }
            const PszHintItem hints[5] = {
                { ok_ic, "NEXT" }, { PSZ_PROMPT_WEST, "TEST VOICE" },
                { PSZ_PROMPT_L, "ROTATE" }, { PSZ_PROMPT_R, "ROTATE" }, { back_ic, "BACK" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 5);
            return 1;
        }

        if (st->page_id == 2) {
            /* Name Entry: sleek top header + live typed name while DS transparent keyboard handles all letters/kana! */
            int bw = 420, bh = 68;
            int bx = vp.x + (vp.w - bw) / 2;
            int by = vp.y + 10;
            fe_draw_psz_window(ren, bx, by, bw, bh, tsc, "ENTER CHARACTER NAME");
            char nline[48];
            snprintf(nline, sizeof(nline), "NAME: %s_", st->cc_name[0] ? st->cc_name : "");
            int nw = psz_ui_text_width(nline, tsc);
            psz_ui_draw_text(ren, bx + (bw - nw) / 2, by + rib_h + 14, tsc, 20, 34, 56, 255, nline);

            const PszHintItem hints[4] = {
                { ok_ic, "TYPE" }, { back_ic, "BACKSPACE" }, { PSZ_PROMPT_L, "CHARSET" }, { PSZ_PROMPT_START, "FINISH" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 2; /* Keep real ov011 DS on-screen keyboard transparently interactive! */
        }

        if (st->page_id == 3) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "CONFIRM CHARACTER");
            int sum_h = 136;
            fe_fill_rect(ren, inner_x, cur_y, inner_w, sum_h, 232, 242, 252, 230);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, sum_h, 124, 158, 192, 220);
            char l1[48], l2[64], l3[64];
            snprintf(l1, sizeof(l1), "NAME:  %s", st->cc_name[0] ? st->cc_name : "HUNTER");
            snprintf(l2, sizeof(l2), "CLASS: %s (%s %s)",
                     psz_class_name_safe(st->cc_class_id),
                     psz_class_race_safe(st->cc_class_id),
                     psz_class_arch_safe(st->cc_class_id));
            snprintf(l3, sizeof(l3), "VOICE: %d/8   |   MAG COLOR: %d/4",
                     (st->cc_voice % 8) + 1, (st->cc_mag_col % 4) + 1);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 16, tsc, 20, 32, 54, 255, l1);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 52, 1, 42, 74, 118, 255, l2);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 76, 1, 56, 86, 122, 255, l3);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 106, 1, 186, 108, 12, 255, "CREATE THIS CHARACTER AND SAVE?");
            cur_y += sum_h + 14;

            fe_draw_pill(ren, inner_x, cur_y, inner_w, 46, st->cursor == 0, tsc, "YES - CREATE CHARACTER", NULL, NULL);
            cur_y += 54;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, 46, st->cursor != 0, tsc, "NO - EDIT NAME", NULL, NULL);

            const PszHintItem hints[2] = { { ok_ic, "CONFIRM" }, { back_ic, "BACK" } };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }
    }

    return 0;
}

#endif /* PSZ_FRONTEND_UI_H */
