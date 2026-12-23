/* LockChallenge_Init__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a lock challenge up: resolves its trigger and its links and, when it is guarded by
 * an enemy wave, waits for that wave to be finished.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
} Moby;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct LockChallengeParams {
    TriggerLink trigger;            /* 0x00 */
    MobyLink unk_04;                /* 0x04 */
    MobyLink unk_08;                /* 0x08 */
    MobyLink wave;                  /* 0x0C */
    MobyLink unk_10;                /* 0x10 */
    MobyLink unk_14;                /* 0x14 */
    MobyLink unk_18;                /* 0x18 */
} LockChallengeParams;

#define ENEMY_WAVE_ID 0x1338F3CE

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void LockChallenge_Finished__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *member, void (*finished)(Moby *));

int LockChallenge_Init__FP4Moby(Moby *self)
{
    LockChallengeParams *params = self->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_04, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_08, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_10, 0))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_18, 0);
    if (params->wave.moby->type->id == ENEMY_WAVE_ID) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self,
                                           LockChallenge_Finished__FP4Moby);
        self->flags &= ~0x10;
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_14, 0);
    return 1;
}
