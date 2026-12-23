/* MoneyClipLure_Update__FP4Mobyf -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the lure's current phase: thrown, waiting to settle, or on the ground
 * attracting enemies until its time runs out.
 */

typedef struct PLAYER PLAYER;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x1E];
    int flags;                              /* 0x64 */
    char pad_68[0x08];
    float timer;                            /* 0x70 */
} Moby;

extern PLAYER *g_pActivePlayer;

extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int MOBY_GetEnemyCanUpdate__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MoneyClipLure_UpdateLaunch__FP4Moby(Moby *moby);
extern void MoneyClipLure_UpdateWaitGround__FP4Moby(Moby *moby);
extern void MoneyClipLure_PhazeOut__FP4Moby(Moby *moby);
extern void MoneyClipLure_Checking__FP4Moby(Moby *moby);

void MoneyClipLure_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer))
        moby->flags |= 0x20;
    else
        moby->flags &= ~0x20;

    switch (moby->mode) {
    case 1:
        MoneyClipLure_UpdateLaunch__FP4Moby(moby);
        break;
    case 2:
        MoneyClipLure_UpdateWaitGround__FP4Moby(moby);
        break;
    case 3:
        if (MOBY_GetEnemyCanUpdate__Fv()) {
            moby->timer -= 1.0f;
            if (moby->timer <= 0.0f) {
                MoneyClipLure_PhazeOut__FP4Moby(moby);
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                break;
            }
        }
        MoneyClipLure_Checking__FP4Moby(moby);
        break;
    }
}
