// FUN_020c35d4 - readable. matched: src/arm9/FUN_020c35d4.c
/* Initialize a 2D character text canvas and map its BG screen tiles using the descriptor's screen, layer, and bounds. */
#include "psz_game_v10.h"

void TextCanvas_InitFromDesc(G10TextCanvas *canvas, const G10TextCanvasDesc *desc)
{
    u32 char_bases[2][4];
    u32 scr_bases[2][4];
    int pos_x;
    int pos_y;
    int width_tiles = 0;
    int height_tiles;

    char_bases[0][0] = G10_GxMainBg0CharPtr();
    char_bases[0][1] = G10_GxMainBg1CharPtr();
    char_bases[0][2] = G10_GxMainBg2CharPtr();
    char_bases[0][3] = G10_GxMainBg3CharPtr();
    char_bases[1][0] = G10_GxSubBg0CharPtr();
    char_bases[1][1] = G10_GxSubBg1CharPtr();
    char_bases[1][2] = G10_GxSubBg2CharPtr();
    char_bases[1][3] = G10_GxSubBg3CharPtr();
    scr_bases[0][0] = G10_GxMainBg0ScrPtr();
    scr_bases[0][1] = G10_GxMainBg1ScrPtr();
    scr_bases[0][2] = G10_GxMainBg2ScrPtr();
    scr_bases[0][3] = G10_GxMainBg3ScrPtr();
    scr_bases[1][0] = G10_GxSubBg0ScrPtr();
    scr_bases[1][1] = G10_GxSubBg1ScrPtr();
    scr_bases[1][2] = G10_GxSubBg2ScrPtr();
    scr_bases[1][3] = G10_GxSubBg3ScrPtr();
    pos_x = desc->pos_x;
    canvas->offset_x = pos_x % G10_TILE_SIZE_PX;
    pos_y = desc->pos_y;
    canvas->offset_y = pos_y % G10_TILE_SIZE_PX;
    width_tiles = G10_TextCanvasCalcTiles(canvas, desc->width_px, desc->pos_x);
    height_tiles = G10_TextCanvasCalcTiles(canvas, desc->height_px, desc->pos_y);
    {
        u32 base = char_bases[desc->screen_id][desc->bg_layer];
        G10_G2dCharCanvasInit(canvas->canvas_obj, base + G10_AS_U32(desc->base_tile) * G10_TILE_4BPP_BYTES, width_tiles, height_tiles, 4);
    }
    {
        void *font = G10_FontMgrGetDefaultFont(G10_FontMgrGetInstance());
        canvas->canvas_ptr = canvas->canvas_obj;
        canvas->font_ptr = font;
    }
    canvas->text_flags = 0;
    canvas->line_spacing = 1;
    G10_G2dMapScrToCharText(scr_bases[desc->screen_id][desc->bg_layer], width_tiles, height_tiles, pos_x / G10_TILE_SIZE_PX, pos_y / G10_TILE_SIZE_PX, G10_TEXT_SCREEN_COLS, desc->base_tile, 0);
    canvas->palette_slot = desc->palette_slot;
}
