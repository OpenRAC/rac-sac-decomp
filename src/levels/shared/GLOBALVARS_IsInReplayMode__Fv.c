/* GLOBALVARS_IsInReplayMode__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports replay mode: never in hardcore mode, otherwise whenever the replay
 * counter of the global variables is non-zero.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_028290.c.
 */

typedef struct GLOBALVARS GLOBALVARS;

struct GLOBALVARS {
    int pad_00[0x3B5];
    int replayCount;                 /* 0xED4 */
};

extern GLOBALVARS *pGV;
extern int GLOBALVARS_IsInHardcoreMode__Fv(void);

typedef struct { unsigned char value; } SelectorResult;

int GLOBALVARS_IsInReplayMode__Fv(void)
{
    SelectorResult result;

    result.value = 0;
    if (GLOBALVARS_IsInHardcoreMode__Fv() == 0) {
        result.value = pGV->replayCount != 0;
    }
    return result.value;
}
