/* Update__13MobyFlameType -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down every active burning effect. An effect whose time is over leaves its moby
 * and goes back to the free list. The others fade the sound of their fire, damage the
 * burning moby and, at their interval, spread the fire to one moby nearby.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float health;                           /* 0x274 */
} PLAYER;

/* One virtual method: the adjustment of the object, then the code. */
typedef struct MobyFlameMethod {
    short delta;
    short index;
    int (*call)(void *self, Moby *moby);
} MobyFlameMethod;

typedef struct MobyFlameVTable {
    char pad_00[0x10];
    MobyFlameMethod remove;                 /* 0x10 */
    MobyFlameMethod attach;                 /* 0x18 */
    MobyFlameMethod detach;                 /* 0x20 */
} MobyFlameVTable;

typedef struct MobyFlameConfig {
    unsigned int duration;                  /* 0x00 */
    float unk_04;                           /* 0x04 */
    unsigned int spreadInterval;            /* 0x08 */
    float spreadRange;                      /* 0x0C */
} MobyFlameConfig;

typedef struct MobyFlame {
    char pad_00[0x8];
    const MobyFlameVTable *vtable;          /* 0x08 */
    char pad_0C[0x10];
    unsigned int sound;                     /* 0x1C */
    int unk_20;                             /* 0x20 */
    unsigned int timeLeft;                  /* 0x24 */
    unsigned int spreadCount;               /* 0x28 */
    Moby *moby;                             /* 0x2C */
    MobyFlameConfig config;                 /* 0x30 */
    unsigned int maxSpread;                 /* 0x40 */
    int unk_44;                             /* 0x44 */
    float damage;                           /* 0x48 */
    int strength;                           /* 0x4C */
    unsigned int gadget;                    /* 0x50 */
    PLAYER *player;                         /* 0x54 */
    struct MobyFlame *next;                 /* 0x58 */
} MobyFlame;

typedef struct MobyFlame_actorList {
    MobyFlame *used;                        /* 0x00 */
    MobyFlame *free;                        /* 0x04 */
} MobyFlame_actorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    MobyFlame_actorList *list;              /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L01_003B3088;
extern PLAYER *g_pActivePlayer;
extern const VEC3 g_zeroVec3;
extern void SOUND_SetVolume__FUif(unsigned int sound, float volume);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int damage);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *center, float radius, int a, int b, int c, int category);
extern int MobyFlame_CanBurn__FP4Moby(Moby *moby);
extern void MobyFlame_QueueSpawn__FP4MobyP15MobyFlameConfigfUiP6PLAYER18MobyDamageStrength(Moby *moby, MobyFlameConfig *config, float damage, unsigned int gadget, PLAYER *player, int strength);
extern void MobyFlame_SpawnQueue__Fv(void);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* The time is counted in frames, twenty-five a second. */
static __inline__ float GetSeconds(const unsigned int *frames)
{
    return *frames / 25.0f;
}

static __inline__ unsigned int Decrement(unsigned int *counter)
{
    return --*counter;
}

/* The fire fades out in the last second. */
static __inline__ float GetVolume(const MobyFlame *flame)
{
    float full = 1.0f;
    float fade = GetSeconds(&flame->timeLeft);

    return *Min(&full, &fade);
}

static __inline__ void Remove(MobyFlame *self, Moby *moby)
{
    int (*call)(void *, Moby *) = self->vtable->remove.call;

    call((char *)self + self->vtable->remove.delta, moby);
}

static __inline__ void Detach(MobyFlame *self, Moby *moby)
{
    int (*call)(void *, Moby *) = self->vtable->detach.call;

    call((char *)self + self->vtable->detach.delta, moby);
}

void Update__13MobyFlameType(void *self)
{
    ACTOR_Block *block;

    for (block = D_L01_003B3088; block != 0; block = block->next) {
        MobyFlame_actorList *list = block->list;
        MobyFlame *previous = 0;
        MobyFlame *next;
        MobyFlame *flame = list->used;
        int count = block->count;

        for (; flame != 0; flame = next) {
            next = flame->next;

            if (flame->timeLeft != 0) {
                Moby *found[12];

                if (Decrement(&flame->timeLeft) == 0) {
                    Detach(flame, flame->moby);
                    Remove(flame, flame->moby);
                    flame->timeLeft = 0;
                    if (previous != 0) {
                        previous->next = next;
                    } else {
                        list->used = next;
                    }
                    count--;
                    flame->next = list->free;
                    list->free = flame;
                    continue;
                }
                SOUND_SetVolume__FUif(flame->sound, GetVolume(flame));
                if (flame->damage > 0.0f && !(flame->moby->flags & 8)) {
                    if (flame->moby == g_pActivePlayer->moby) {
                        GLOBALVARS_ResetBoltMultiplier__Fv();
                        g_pActivePlayer->health -= flame->damage;
                    } else {
                        int damage = MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(flame->moby, flame->damage, 0, flame->strength, &flame->moby->pos, &g_zeroVec3, 0);

                        if (flame->player != 0) {
                            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(flame->player, flame->gadget, flame->moby, damage);
                        }
                    }
                }
                if (flame->config.spreadInterval != 0 && flame->timeLeft % flame->config.spreadInterval == 0) {
                    unsigned int count;
                    unsigned int i;

                    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 12, &flame->moby->pos, flame->config.spreadRange, 0x69, 1, 2, 1);
                    for (i = 0; i < count; i++) {
                        if (found[i] != flame->moby && MobyFlame_CanBurn__FP4Moby(found[i])) {
                            flame->spreadCount++;
                            if (flame->spreadCount <= flame->maxSpread) {
                                MobyFlame_QueueSpawn__FP4MobyP15MobyFlameConfigfUiP6PLAYER18MobyDamageStrength(found[i], &flame->config, flame->damage, flame->gadget, flame->player, flame->strength);
                                break;
                            }
                        }
                    }
                }
            }
            previous = flame;
        }
        block->count = count;
    }
    MobyFlame_SpawnQueue__Fv();
}
