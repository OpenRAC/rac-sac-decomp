/* HEALTHUP_InitOnce__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the health-up effect in its idle state. The word beside it is cleared
 * only when it is zero already, a store without effect that the retail code has.
 */

typedef struct HEALTHUP_State {
    int phase;                  /* 0x00 */
} HEALTHUP_State;

extern HEALTHUP_State g_Healthup;
extern int D_L01_0027DE24;

void HEALTHUP_InitOnce__Fv(void)
{
    g_Healthup.phase = 0;
    if (D_L01_0027DE24 == 0) {
        D_L01_0027DE24 = 0;
    }
}
