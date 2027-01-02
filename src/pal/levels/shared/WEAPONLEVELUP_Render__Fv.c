/* WEAPONLEVELUP_Render__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws one frame of the weapon level-up screen: the background layer, the post
 * effects, the upgraded weapon and the overlay layer.
 */

typedef struct LevelUpWeapon LevelUpWeapon;

extern LevelUpWeapon D_L01_0031B6C0;

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void DRAW_RenderBegin__Fv(void);
extern void DRAW_Render__F10DRAW_LayerT0(int first, int last);
extern void RENDEREFFECT_DoPostProcessing__Ff(float dt);
extern void WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon(LevelUpWeapon *weapon);
extern void SYSTEM_EndFrame__Fv(void);

void WEAPONLEVELUP_Render__Fv(void)
{
    UPDATE_BeginFrame__Fb(1);
    DRAW_RenderBegin__Fv();
    DRAW_Render__F10DRAW_LayerT0(0x1E, 0x1E);
    RENDEREFFECT_DoPostProcessing__Ff(1.0f / 25.0f);
    WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon(&D_L01_0031B6C0);
    DRAW_Render__F10DRAW_LayerT0(0x1F, 0x1F);
    SYSTEM_EndFrame__Fv();
}
