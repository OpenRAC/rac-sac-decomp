/* DestroyMoby__13SensorDogTrap -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the moby of the sensor dog trap. The first two flags of the call are set when
 * field 0x5C of the moby is set, when it has no reward record, or when field 0x0C of that
 * record is set; the last flag is always set.
 */

typedef struct Moby {
    char pad_00[0x5C];
    int unk_5C;         /* 0x5C */
    char pad_60[4];
    int flags;          /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0xC];
    int unk_0C; /* 0x0C */
} RewardInfo;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} TrapOwner;

typedef struct {
    int unk_00;
    TrapOwner *owner; /* 0x04 */
} SensorDogTrap;

extern RewardInfo *MOBY_GetRewardInfo__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__13SensorDogTrap(SensorDogTrap *self)
{
    Moby *moby = self->owner->moby;
    RewardInfo *reward = MOBY_GetRewardInfo__FPC4Moby(moby);
    int flag = 0;

    if (moby->unk_5C || !reward || reward->unk_0C)
        flag = 1;
    moby->flags &= ~8;
    MOBY_DestroyMoby__FP4MobybN21(moby, flag, flag, 1);
}
