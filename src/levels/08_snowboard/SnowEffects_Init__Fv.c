/* SnowEffects_Init__Fv -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the snow, ribbon trail, snowboard spray and snowboard clump effects
 * that are not registered yet.
 */

extern int D_L08_001F08C0;
extern int D_L08_001F08C4;
extern int D_L08_001F08C8;
extern int D_L08_001F08CC;
extern char D_L08_001F08D8[];
extern int D_L08_0029C06C;
extern int D_L08_0029C194;
extern int D_L08_0029C414;
extern int D_L08_0029C418;
extern unsigned int D_L08_00321C68;
extern unsigned int D_L08_00321C6C;
extern unsigned int D_L08_00321C70;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern int GENPAR_SnowRegister__FUi(unsigned int material);
extern void GENPAR_SnowRefreshConfig__FP17GENPAR_SnowConfigUi(void *config, unsigned int material);
extern int GENPAR_SnowboardSprayRegister__FUi(unsigned int material);
extern int GENPAR_SnowboardClumpRegister__FUi(unsigned int material);

void SnowEffects_Init__Fv(void)
{
    if (D_L08_001F08C0 == -1) {
        unsigned int material = DRAW_SetMaterialTexHandle__FUii(D_L08_00321C68, D_L08_0029C414);

        D_L08_001F08C0 = GENPAR_SnowRegister__FUi(material);
        GENPAR_SnowRefreshConfig__FP17GENPAR_SnowConfigUi(D_L08_001F08D8, material);
    }
    if (D_L08_001F08C4 == -1) {
        D_L08_001F08C4 = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(7, D_L08_0029C418, 0, 0, 0, 0, 6);
    }
    if (D_L08_001F08C8 == -1) {
        D_L08_00321C6C = DRAW_SetMaterialTexHandle__FUii(D_L08_00321C6C, D_L08_0029C194);
        D_L08_001F08C8 = GENPAR_SnowboardSprayRegister__FUi(D_L08_00321C6C);
    }
    if (D_L08_001F08CC == -1) {
        D_L08_00321C70 = DRAW_SetMaterialTexHandle__FUii(D_L08_00321C70, D_L08_0029C06C);
        D_L08_001F08CC = GENPAR_SnowboardClumpRegister__FUi(D_L08_00321C70);
    }
}
