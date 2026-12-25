/* Update__11ArenaGetHitf -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the enemy through its knockback or its hit animation, and marks the reaction
 * as finished once that is over and the timer has run out.
 */

struct AnimData;
typedef struct AnimData AnimData;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct LaunchAnims {
    unsigned char anims[4];
} LaunchAnims;

typedef struct KnockbackData {
    char pad_00[0x20];
} KnockbackData;

typedef struct KnockbackMover {
    struct Navigate *navigate; /* 0x00 */
    float field_04; /* 0x04 */
} KnockbackMover;

typedef struct GetHitData {
    KnockbackData knockback; /* 0x00 */
    KnockbackMover mover; /* 0x20 */
    LaunchAnims anims; /* 0x28 */
    unsigned char knockedBack; /* 0x2C */
    unsigned char finished; /* 0x2D */
    unsigned char animStep; /* 0x2E */
    float timer; /* 0x30 */
} GetHitData;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    struct GetHitData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} BehaviorOwner;

typedef struct KnockbackConfig {
    char pad_00[0x8];
} KnockbackConfig;

typedef struct ArenaGetHitConfig {
    const AnimData *anim; /* 0x00 */
    float hitInterval; /* 0x04 */
    KnockbackConfig knockback; /* 0x08 */
} ArenaGetHitConfig;

typedef struct ArenaGetHit {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
    char pad_08[0x8];
    const ArenaGetHitConfig *config; /* 0x10 */
    float hitTimer; /* 0x14 */
} ArenaGetHit;

extern int Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(KnockbackData *knockback, const KnockbackConfig *config, Moby *moby, void *mover, unsigned char *step, LaunchAnims anims);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void CountdownTimer__13ArenaBehaviorPff(ArenaGetHit *self, float *timer, float elapsed);
extern void Update__13ArenaBehaviorf(ArenaGetHit *self, float deltaTime);

static __inline__ int UpdateKnockback(KnockbackData *knockback, const KnockbackConfig *config, Moby *moby, void *mover, unsigned char *step, LaunchAnims anims)
{
    return Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(knockback, config, moby, mover, step, anims);
}

/* Counts a timer down and tells whether it has run out. */
#define COUNT_DOWN(self, timer, deltaTime, expired) \
    do { \
        (expired) = 0; \
        CountdownTimer__13ArenaBehaviorPff((self), &(timer), (deltaTime)); \
        if ((timer) <= 0.0f) { \
            (timer) = 0.0f; \
            (expired) = 1; \
        } \
    } while (0)

void Update__11ArenaGetHitf(ArenaGetHit *self, float deltaTime)
{
    GetHitData *data = self->owner->data;
    Moby *moby = self->owner->moby;
    int done;
    int expired;

    if (data->knockedBack) {
        done = UpdateKnockback(
            &data->knockback, &self->config->knockback, moby, &data->mover,
            data->animStep != 0xFF ? &data->animStep : 0, data->anims);
        if (done) {
            data->knockedBack = 0;
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 3.0f, 0, 1);
        }
    } else {
        done = MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) != 0;
    }
    COUNT_DOWN(self, data->timer, deltaTime, expired);
    if (done && expired && !data->finished) {
        data->finished = 1;
    }
    Update__13ArenaBehaviorf(self, deltaTime);
}
