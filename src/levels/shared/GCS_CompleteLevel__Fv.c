/* GCS_CompleteLevel__Fv -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a giant battle: gives experience that grows with a global value, then plays the
 * final movie after the last battle or changes to the next level.
 */

typedef struct GCS_Level {
    char pad_00[0x0C];
    int nextLevel;                          /* 0x0C */
} GCS_Level;

typedef struct GCS {
    char pad_00[0x441AC];
    const GCS_Level *level;                 /* 0x441AC */
} GCS;

extern GCS g_gcs;
extern int D_L24_003A3010;
extern int G_levelId;

extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern unsigned int fptoui(float x);
extern void GLOBALVARS_AddClankExperience__Fi(int amount);
extern void FinalCredits_MovieFinishedCB__FPv(void *data);
extern void VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int a1, void (*callback)(void *data), void *data, int a4, int a5);
extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);

static __inline__ const int *Min(const int *a, const int *b)
{
    return *b < *a ? b : a;
}

/* The experience grows with the value, up to a limit. */
static __inline__ void AddExperience(void)
{
    int most = 830;
    unsigned int value = *Min(&D_L24_003A3010, &most);

    GLOBALVARS_AddClankExperience__Fi(fptoui(value * 5000.0f / 830.0f + 4000.0f));
}

void GCS_CompleteLevel__Fv(void)
{
    LEVEL_OnSuccessfulCompletion__Fv();
    AddExperience();
    if (G_levelId == 32) {
        VID_MovieRequest__FUibPFPv_vPviT1(3, 0, FinalCredits_MovieFinishedCB__FPv, 0, 0, 1);
    } else {
        UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(g_gcs.level->nextLevel);
    }
}
