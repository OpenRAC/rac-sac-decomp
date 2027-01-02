/* CardGadgetBotEvent2_Reward__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Rewards the player after the gadget bot event: a point total of exactly 77700
 * shows a message and sets a flag, and every score gives experience.
 */

extern unsigned char D_L15_00306B2C;

extern int TimedButtonController_GetPointTotal__Fv(void);
extern void TimedButtonController_GiveExperienceBasedOnScore__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void CardGadgetBotEvent2_Reward__Fv(void)
{
    if (TimedButtonController_GetPointTotal__Fv() == 77700) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(27, 0xFF, 4);
        D_L15_00306B2C = 0x40;
    }
    TimedButtonController_GiveExperienceBasedOnScore__Fv();
}
