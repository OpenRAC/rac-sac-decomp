/* Spitfire_Detonate__FP4Moby -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the spitfire up: stops its loop sound, plays the blast, and hits every
 * moby in the damage range with a share of the melee damage of the player.
 * The hit handler of a moby is tested twice: once before the direction is
 * worked out, and again in the helper that calls it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

/* Settings shared by the shots of one emitter. */
typedef struct Spitfire_EmitterConfig {
    char pad_00[0x38];
    unsigned int soundBank;         /* 0x38 */
    unsigned int launchSoundId;     /* 0x3C */
    unsigned int loopSoundId;       /* 0x40 */
    unsigned int blastSoundId;      /* 0x44 */
    int blastEffect;                /* 0x48 */
    SoundHandle loopSound;          /* 0x4C */
    SoundHandle launchSound;        /* 0x54 */
    SoundHandle blastSound;         /* 0x5C */
} Spitfire_EmitterConfig;

typedef struct PLAYER {
    char pad_00[0x260];
    struct Moby *moby;              /* 0x260 */
} PLAYER;

typedef struct SpitfireState {
    PLAYER *owner;                  /* 0x00 */
    VEC3 dir;                       /* 0x04 */
    float damage;                   /* 0x10 */
    VEC3 side;                      /* 0x14 */
    float speed;                    /* 0x20 */
    int damageId;                   /* 0x24 */
    int soundHandle;                /* 0x28 */
    const Spitfire_EmitterConfig *config;   /* 0x2C */
} SpitfireState;

typedef int (*HitFn)(struct Moby *self, float damage, int type, int strength, const VEC3 *pos,
                     const VEC3 *dir, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float height;                   /* 0x3C */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    SpitfireState *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DamageInfo {
    char pad_00[8];
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

extern DamageInfo g_weaponstats_damageInfo[];
extern PlayerRef g_pActivePlayer;
extern float sqrtf(float x);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound,
    float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern float Spitfire_GetDamageRange__Ff(float value);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **found, int max,
    const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern float PLAYER_GetBaseMeleeDamage__FP6PLAYER(PLAYER *player);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v, float epsilon)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < epsilon)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float GetMeleeDamage(PLAYER *player, float scale)
{
    return PLAYER_GetBaseMeleeDamage__FP6PLAYER(player) * scale;
}

static __inline__ void Damage(Moby *target, float damage, int damageId, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    if (target->type->hit != 0) {
        const DamageInfo *info = &g_weaponstats_damageInfo[damageId];

        target->type->hit(target, damage, info->type, info->strength, pos, dir, source);
    }
}

void Spitfire_Detonate__FP4Moby(Moby *self)
{
    SpitfireState *state = self->state;
    Moby *found[32];
    int count;
    int i;

    MOBY_StopSound__FUi(state->soundHandle);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->config->blastSound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(state->config->blastEffect, &self->pos);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, &self->pos,
        Spitfire_GetDamageRange__Ff(state->damage), 0x129, 0x101, 0x36, 1);
    for (i = 0; i < count; i++) {
        Moby *target = found[i];

        if (target->type->hit != 0) {
            VEC3 pos;
            VEC3 dir;

            Copy(&pos, &target->pos);
            Subtract(&dir, &pos, &self->pos);
            Normalize(&dir, 9.5367431640625e-07f);
            Damage(target, GetMeleeDamage(g_pActivePlayer.player, 0.8f), state->damageId, &pos, &dir, self);
        }
    }
}
