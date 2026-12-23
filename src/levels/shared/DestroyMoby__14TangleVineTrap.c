/* DestroyMoby__14TangleVineTrap -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the trapped moby; its reward information and one of its own fields
 * decide the first two flags of the call.
 */

typedef struct Moby {
    char pad_00[0x5C];
    int unk_5C;                     /* 0x5C */
} Moby;

typedef struct RewardInfo {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
} RewardInfo;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct TangleVineTrap {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} TangleVineTrap;

extern RewardInfo *MOBY_GetRewardInfo__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__14TangleVineTrap(TangleVineTrap *self)
{
    Moby *moby = self->machine->moby;
    RewardInfo *reward = MOBY_GetRewardInfo__FPC4Moby(moby);
    int flag = moby->unk_5C != 0 || reward == 0 || reward->unk_0C != 0;

    MOBY_DestroyMoby__FP4MobybN21(moby, flag, flag, 1);
}
