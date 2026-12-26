/* BendyLine_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards its six arguments to the line registration helper, with the
 * render data as the seventh, and returns the index of the registered system.
 *
 * Adapted from src/levels/shared/LevelUpBolt_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

typedef struct DRAW_Layer DRAW_Layer;
typedef int DRAW_ZWriteMode;
typedef int DRAW_ColorKeyMode;
typedef int DRAW_BloomMode;
typedef int DRAW_BlendMode;

extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(void *a, int b, int c, int d, int e, int f, void *g);
extern unsigned int D_L03_00161D00;

int BendyLine_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    DRAW_Layer *layer,
    int param1,
    DRAW_ZWriteMode z_write_mode,
    DRAW_ColorKeyMode color_key_mode,
    DRAW_BloomMode bloom_mode,
    DRAW_BlendMode blend_mode)
{
    return Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(layer, param1, z_write_mode, color_key_mode,
                bloom_mode, blend_mode, &D_L03_00161D00);
}
