/* LevelUpBolt_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the level-up bolt: hands its six arguments
 * on together with the function that updates and draws the lines.
 */

typedef struct DRAW_Layer DRAW_Layer;
typedef int DRAW_ZWriteMode;
typedef int DRAW_ColorKeyMode;
typedef int DRAW_BloomMode;
typedef int DRAW_BlendMode;

extern void Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(void *a, int b, int c, int d, int e, int f, void (*update)(void));
extern void func_L01_049438(void);

void LevelUpBolt_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    DRAW_Layer *layer,
    int param1,
    DRAW_ZWriteMode z_write_mode,
    DRAW_ColorKeyMode color_key_mode,
    DRAW_BloomMode bloom_mode,
    DRAW_BlendMode blend_mode)
{
    Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(layer, param1, z_write_mode, color_key_mode,
                bloom_mode, blend_mode, func_L01_049438);
}
