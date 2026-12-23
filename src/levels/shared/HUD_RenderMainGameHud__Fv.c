/* HUD_RenderMainGameHud__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every element of the main in-game HUD.
 */

extern void PLAYER_RenderHudElements__Fv(void);
extern void HUD_RenderBoltCounter__Fv(void);
extern void HUD_RenderAmmoCounter__Fv(void);
extern void HUD_RenderAmmoCounter_R__Fv(void);
extern void HUD_RenderHealth__Fv(void);
extern void HUD_RenderOneLiner__Fv(void);

void HUD_RenderMainGameHud__Fv(void)
{
    PLAYER_RenderHudElements__Fv();
    HUD_RenderBoltCounter__Fv();
    HUD_RenderAmmoCounter__Fv();
    HUD_RenderAmmoCounter_R__Fv();
    HUD_RenderHealth__Fv();
    HUD_RenderOneLiner__Fv();
}
