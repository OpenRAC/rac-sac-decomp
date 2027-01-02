/* func_FE_007F80 -- 196 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down to a level change, fades the screen to black, and once the fade is complete
 * hands the pending level to the globals. Returns 1 when the screen is fully covered.
 * The end of the countdown is noted in a flag that is tested right afterwards.
 */

typedef struct McpGlobals {
    int unk_00;
    int level;                      /* 0x04 */
} McpGlobals;

typedef struct GlobalVars {
    char pad_0000[0xF755];
    unsigned char unk_F755;         /* 0xF755 */
} GlobalVars;

typedef struct { GlobalVars *p; } GlobalVarsRef;

extern McpGlobals *g_pMcpGlobals;
extern GlobalVarsRef pGV;
extern int D_FE_000F04D4;
extern unsigned char D_FE_000F04B8;
extern int D_FE_000F04AC;

extern void CONTROLLER_ForcedContextRefresh__FUi(unsigned int mask);
extern void FADEOVERLAY_Update__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);

static __inline__ int CountDown(int *timer)
{
    int done = 0;

    if (--*timer < 0) {
        *timer = -1;
        done = 1;
    }
    return done;
}

int func_FE_007F80(void)
{
    CONTROLLER_ForcedContextRefresh__FUi(0x200);
    FADEOVERLAY_Update__Fv();
    if (CountDown(&D_FE_000F04D4)) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            if (!D_FE_000F04B8) {
                D_FE_000F04B8 = 1;
                g_pMcpGlobals->level = D_FE_000F04AC;
                D_FE_000F04AC = -1;
                pGV.p->unk_F755 = 0;
            }
            return 1;
        }
    }
    return 0;
}
