/* GAMEMAP_Render__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the HUD map texture at its screen rectangle when a map is valid.
 */

struct AglTexture;

extern int GAMEMAP_IsMapValid__Fv(void);
extern struct AglTexture *GetHUDMapTextureID__14DrawObjManager(void);
extern void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(struct AglTexture *texture, short x, short y,
                                                                  unsigned short w, unsigned short h,
                                                                  unsigned short u0, unsigned short v0,
                                                                  unsigned short u1, unsigned short v1,
                                                                  unsigned int color);

extern unsigned short D_FE_000FC7E6;
extern unsigned short D_FE_000FC7E8;
extern short D_FE_000FC7EA;
extern short D_FE_000FC7EC;

void GAMEMAP_Render__Fv(void)
{
    if (GAMEMAP_IsMapValid__Fv() == 0)
        return;
    HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(GetHUDMapTextureID__14DrawObjManager(), D_FE_000FC7EA,
                                                          D_FE_000FC7EC, D_FE_000FC7E6, D_FE_000FC7E8, 0, 0,
                                                          0x1FF, 0x1FF, 0xFFFFFFFF);
}
