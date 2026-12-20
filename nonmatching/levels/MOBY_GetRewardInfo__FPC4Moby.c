/* MOBY_GetRewardInfo__FPC4Moby -- 132 bytes, LEVEL1.REL:0x05C1C0 (30 placements).
 * Not a match.
 *
 * Searches the moby type's reward table for the entry of the current level
 * and returns it, or 0 when there is none.
 *
 * Profile gnu-ee-20261015 (-O2 -G0): the body is 128 bytes against the retail's 132 from body byte 0x0. The
 * compiler hoists the class pointer out of the loop, where the retail
 * reloads it on every iteration.
 *
 * Reopen with a source form in which the class pointer is reloaded each iteration
 * without an extra access (for example a member accessor of the C++ class).
 */

typedef struct RewardInfo {
    int levelId;                    /* 0x00 */
    char pad_04[0xC];
} RewardInfo;

typedef struct MobyTypeInfo {
    char pad_00[0x34];
    RewardInfo *rewards;            /* 0x34 */
    unsigned int numRewards;        /* 0x38 */
} MobyTypeInfo;

typedef struct MobyClass {
    char pad_00[0x10];
    MobyTypeInfo *info;             /* 0x10 */
} MobyClass;

typedef struct Moby {
    char pad_00[0x40];
    MobyClass *pClass;              /* 0x40 */
} Moby;

extern int G_levelId;

RewardInfo *MOBY_GetRewardInfo__FPC4Moby(const Moby *self)
{
    RewardInfo *rewards;
    RewardInfo *result;
    unsigned int i;

    rewards = self->pClass->info->rewards;
    if (rewards == 0) {
        return 0;
    }
    result = 0;
    for (i = 0; i < self->pClass->info->numRewards; i++) {
        if (rewards[i].levelId == G_levelId) {
            result = &rewards[i];
            break;
        }
    }
    return result;
}
