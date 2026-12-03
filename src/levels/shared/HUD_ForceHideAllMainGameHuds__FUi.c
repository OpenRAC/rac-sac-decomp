extern void HUD_HideHealth__FUi(unsigned int player);
extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern void HUD_HideAmmoCounter_R__FUi(unsigned int player);
extern void HUD_HideBoltCounter__FUi(unsigned int player);
extern unsigned int HUD_HideOneLiner__FUi(unsigned int player);

void HUD_ForceHideAllMainGameHuds__FUi(unsigned int player)
{
    HUD_HideHealth__FUi(player);
    HUD_HideAmmoCounter__FUi(player);
    HUD_HideAmmoCounter_R__FUi(player);
    HUD_HideBoltCounter__FUi(player);
    HUD_HideOneLiner__FUi(player);
}
