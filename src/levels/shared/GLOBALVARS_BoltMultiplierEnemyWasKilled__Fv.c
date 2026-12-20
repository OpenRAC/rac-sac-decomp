/* GLOBALVARS_BoltMultiplierEnemyWasKilled__Fv -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * During replay, advances the bolt multiplier stage counter when the
 * current stage threshold is reached, otherwise updates the kill count.
 *
 * Adapted from rac5-sm src/levels/01_pokitaru/LEVEL_01_0285A0.c.
 */

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern unsigned int GLOBAL_GetFlag__FUiUc(unsigned int id, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern unsigned int D_FE_001155B8[];

void GLOBALVARS_BoltMultiplierEnemyWasKilled__Fv(void)
{
    unsigned int stage;
    unsigned int kills;

    if (GLOBALVARS_IsInReplayMode__Fv() == 0) {
        return;
    }
    stage = GLOBAL_GetFlag__FUiUc(0x4D, 0xFF);
    kills = GLOBAL_GetFlag__FUiUc(0x4E, 0xFF) + 1;
    if (stage < 12 && kills >= D_FE_001155B8[stage]) {
        GLOBAL_SetFlag__FUiUcUc(0x4D, (stage + 1) & 0xFF, 0xFF);
        GLOBAL_SetFlag__FUiUcUc(0x4E, 0, 0xFF);
        return;
    }
    GLOBAL_SetFlag__FUiUcUc(0x4E, kills & 0xFF, 0xFF);
}
