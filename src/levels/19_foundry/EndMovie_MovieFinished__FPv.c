/* EndMovie_MovieFinished__FPv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs when the closing movie of a level is over: completes the level, opens
 * the next one, leaves for it and removes the object that played the movie.
 */

typedef struct EndMovieParams {
    char pad_00[4];
    int nextLevel;                          /* 0x04 */
    unsigned int unlockLevel;               /* 0x08, 0 for none */
} EndMovieParams;

typedef struct Moby {
    char pad_00[0x54];
    EndMovieParams *params;                 /* 0x54 */
} Moby;

extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void LEVEL_AwardUncollectedBolts__Fv(void);
extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);
extern void GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void EndMovie_MovieFinished__FPv(void *data)
{
    Moby *moby = (Moby *)data;
    EndMovieParams *params = moby->params;

    LEVEL_OnSuccessfulCompletion__Fv();
    LEVEL_AwardUncollectedBolts__Fv();
    UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(params->nextLevel);
    if (params->unlockLevel != 0) {
        GLOBALVARS_SetCanGoToLevel__FUib(params->unlockLevel, 1);
    }
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
