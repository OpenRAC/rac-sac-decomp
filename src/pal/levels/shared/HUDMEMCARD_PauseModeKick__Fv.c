/* HUDMEMCARD_PauseModeKick__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Memory-card pause-mode kick: the first time it runs (flag 0x49 unset), it
 * sets that flag, queues the HUD prompt message and forces an autosave.
 */

extern int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char set);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int flag, unsigned char value, unsigned char extra);
extern void HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii(int type, int msg, int arg);
extern unsigned char G_autosaveForce;

void HUDMEMCARD_PauseModeKick__Fv(void)
{
    if (GLOBAL_GetFlagBit__FUiUc(0x49, 0) == 0) {
        GLOBAL_SetFlagBit__FUiUcUc(0x49, 1, 0);
        HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii(3, 0xB04, 0x71F);
        G_autosaveForce = 1;
    }
}
