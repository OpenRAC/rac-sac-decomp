/* Run the existing handlers in their original order. */

extern void HUD_ShowBoltCounter__Fi(int);
extern void HUD_ShowAmmoCounter__Fi(int);
extern void HUD_ShowHealth__Fi(int);

void HUD_ShowAllMainGameHuds__Fv(void)
{
    HUD_ShowHealth__Fi(0x5a);
    HUD_ShowAmmoCounter__Fi(0x5a);
    HUD_ShowBoltCounter__Fi(0x5a);
}
