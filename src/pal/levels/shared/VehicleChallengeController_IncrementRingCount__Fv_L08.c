/* VehicleChallengeController_IncrementRingCount__Fv -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts one more collected ring; the last one of the level sets the level's flag
 * and announces it once.
 */

extern int g_vcc_ringCount;
extern int G_levelId;
extern unsigned char D_L08_0029112E;
extern unsigned char D_L08_0029112F;

extern int CollectionRing_GetTotalRings__Fv(void);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);

void VehicleChallengeController_IncrementRingCount__Fv(void)
{
    g_vcc_ringCount++;
    if (g_vcc_ringCount == CollectionRing_GetTotalRings__Fv()) {
        if (G_levelId == 8) {
            if (GLOBAL_GetFlagBit__FUiUc(0x1A, 0) == 0) {
                HUD_oneLiner__FPCcUi(0, 1893);
                GLOBAL_SetFlagBit__FUiUcUc(0x1A, 0xFF, 0);
                D_L08_0029112E = 0x40;
            }
        } else if (G_levelId == 17) {
            if (GLOBAL_GetFlagBit__FUiUc(0x1C, 3) == 0) {
                HUD_oneLiner__FPCcUi(0, 1893);
                GLOBAL_SetFlagBit__FUiUcUc(0x1C, 0xFF, 3);
                D_L08_0029112F = 0x40;
            }
        } else {
            if (GLOBAL_GetFlagBit__FUiUc(0x1F, 0) == 0) {
                HUD_oneLiner__FPCcUi(0, 1893);
                GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 0);
                D_L08_0029112F = 0x40;
            }
        }
    }
}
