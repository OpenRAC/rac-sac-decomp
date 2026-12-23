/* BoatEffects_Init__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the boat spray particle system and the boat trail ribbon system,
 * each only once: a handle of -1 means not registered yet.
 */

extern int D_L17_001FABAC;              /* spray particle system */
extern int D_L17_001FABB0;              /* trail ribbon system */
extern unsigned int D_L17_0032D148;     /* spray material */
extern int D_L17_002A792C;              /* spray texture */
extern int D_L17_002A797C;              /* trail texture */

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_BoatSprayRegister__FUi(unsigned int material);
extern int RIBBON_RegisterLinearVOffsetSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zWrite, int colorKey, int alphaKey, int bloom, int blend);

void BoatEffects_Init__Fv(void)
{
    if (D_L17_001FABAC == -1) {
        D_L17_0032D148 = DRAW_SetMaterialTexHandle__FUii(D_L17_0032D148, D_L17_002A792C);
        D_L17_001FABAC = GENPAR_BoatSprayRegister__FUi(D_L17_0032D148);
    }
    if (D_L17_001FABB0 == -1) {
        D_L17_001FABB0 = RIBBON_RegisterLinearVOffsetSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(7, D_L17_002A797C, 0, 0, 0, 0, 1);
    }
}
