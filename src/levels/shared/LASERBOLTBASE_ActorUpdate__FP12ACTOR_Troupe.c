/* LASERBOLTBASE_ActorUpdate__FP12ACTOR_Troupe -- 1764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the laser bolts of a troupe. Checks against the world and against mobys
 * are spread over several frames; a bolt that hits a moby damages it, and a bolt
 * that reaches the end of its path makes its impact effect. Finished bolts are
 * replaced by the last one of their block. The pass-through test follows the hit
 * in both branches, for enemy attacks and for weapons. The weapon branch tests
 * the target's hit handler a second time, and its damage modes 0 and 1 are tested
 * although they take the same damage as the default. The result of the call that
 * plays the impact sound is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ElectroBall_ShockMoby__FP4MobyT0.c.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef int (*HitFn)(Moby *target, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
};

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float damage;                   /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct CollSurfaceInfo {
    int unk_00[8];
} CollSurfaceInfo;

typedef struct LASERBOLTBASE_Config {
    char pad_00[4];
    float speed;                    /* 0x04 */
    char pad_08[4];
    int worldChecksPerFrame;        /* 0x0C */
    char pad_10[4];
    int mobyChecksPerFrame;         /* 0x14 */
    char pad_18[8];
    int mobyFlagsA;                 /* 0x20 */
    int mobyFlagsB;                 /* 0x24 */
    int passThrough;                /* 0x28 */
    char pad_2C[8];
    float lengthStartTime;          /* 0x34 */
    float lengthGrowTime;           /* 0x38 */
    char pad_3C[0x20];
    float timeStep;                 /* 0x5C */
    float invSpeed;                 /* 0x60 */
    float worldStep;                /* 0x64 */
    char pad_68[4];
    float mobyStep;                 /* 0x6C */
    float mobyEarly;                /* 0x70 */
} LASERBOLTBASE_Config;

typedef struct LASERBOLTBASE_Actor {
    float time;                     /* 0x00 */
    float endTime;                  /* 0x04 */
    float worldTime;                /* 0x08 */
    float mobyTime;                 /* 0x0C */
    VEC3 origin;                    /* 0x10 */
    VEC3 dir;                       /* 0x1C */
    int flags;                      /* 0x28 */
    int sound;                      /* 0x2C */
    unsigned int ignore;            /* 0x30 */
} LASERBOLTBASE_Actor;

/* Actor flags. */
#define CHECK_WORLD 1
#define CHECK_MOBYS 2
#define HAS_IMPACT 4

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    char *actors;                   /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

struct ACTOR_Troupe;

typedef struct LASERBOLTBASE_Type {
    char pad_00[4];
    u32 actorSize;                  /* 0x04 */
    char pad_08[0x1C];
    void (*onImpact)(LASERBOLTBASE_Actor *actor, struct ACTOR_Troupe *troupe, VEC3 *pos); /* 0x24 */
} LASERBOLTBASE_Type;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
    char pad_0C[8];
    const LASERBOLTBASE_Type *type; /* 0x14 */
    int count;                      /* 0x18 */
    const LASERBOLTBASE_Config *config; /* 0x1C */
    int worldPhase;                 /* 0x20 */
    int mobyPhase;                  /* 0x24 */
    int damageId;                   /* 0x28 */
    unsigned int attackId;          /* 0x2C */
    unsigned int enemyId;           /* 0x30 */
    Moby *owner;                    /* 0x34 */
} ACTOR_Troupe;

/* The attack number of a troupe that uses weapon damage. */
#define NO_ENEMY_ATTACK 0x299F1299

extern int G_levelId;
extern int G_invalidSoundHandle;
extern DamageInfo g_weaponstats_damageInfo[];

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi(float *outDistance, CollSurfaceInfo *outInfo, Moby **outMoby, const VEC3 *origin, const VEC3 *dir, float length, int flagsA, int flagsB, unsigned int ignore);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void LASERBOLTBASE_ActorDestroy__FP19LASERBOLTBASE_ActorPC20LASERBOLTBASE_Config(LASERBOLTBASE_Actor *actor, const LASERBOLTBASE_Config *config);
extern int func_L01_124DE0(const LASERBOLTBASE_Config *config, int a, const VEC3 *pos);
extern void *memcpy(void *dst, const void *src, u32 size);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ VEC4 *SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
    return out;
}

static __inline__ float GetAttackDamage(unsigned int enemyId, unsigned int attackId)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemyId, attackId, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackType(unsigned int enemyId, unsigned int attackId)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(enemyId, attackId, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackStrength(unsigned int enemyId, unsigned int attackId)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemyId, attackId, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

/* Hits the target with the damage of a weapon. */
static __inline__ int DispatchHit(Moby *target, int index, VEC4 *pos, VEC4 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float damage;

    type = target->type;
    if (type->hit == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        damage = info->damage;
        break;
    case 2:
        damage = info->damage * 0.5f;
        break;
    default:
        damage = info->damage;
        break;
    }
    return type->hit(target, damage, info->type, info->strength, pos, dir, source);
}

void LASERBOLTBASE_ActorUpdate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    const LASERBOLTBASE_Config *config = troupe->config;
    float speed = config->speed;
    u32 actorSize = troupe->type->actorSize;
    void (*onImpact)(LASERBOLTBASE_Actor *, ACTOR_Troupe *, VEC3 *) = troupe->type->onImpact;
    int worldFrames, worldReload, worldWait;
    int mobyFrames, mobyWait, mobyReload;
    ACTOR_Block *block;

    worldFrames = (troupe->count + config->worldChecksPerFrame - 1) / config->worldChecksPerFrame;
    worldWait = troupe->worldPhase;
    worldReload = worldFrames - 1;
    troupe->worldPhase = (worldWait + 1) % worldFrames;
    mobyFrames = (troupe->count + config->mobyChecksPerFrame - 1) / config->mobyChecksPerFrame;
    mobyWait = troupe->mobyPhase;
    mobyReload = mobyFrames - 1;
    troupe->mobyPhase = (mobyWait + 1) % mobyFrames;

    for (block = troupe->blocks; block != 0; block = block->next) {
        LASERBOLTBASE_Actor *actor = (LASERBOLTBASE_Actor *)block->actors;
        LASERBOLTBASE_Actor *end = (LASERBOLTBASE_Actor *)(block->actors + actorSize * block->count);

        do {
            float time = actor->time + config->timeStep;
            int flags;

            if (!(time > actor->endTime + (config->lengthStartTime + config->lengthGrowTime * time))) {
                actor->time = time;
                flags = actor->flags;
                if (flags & CHECK_WORLD) {
                    float from = actor->worldTime;

                    if (worldWait != 0 && time < from) {
                        worldWait--;
                    } else {
                        VEC3 pos;
                        CollSurfaceInfo info;
                        float dist;
                        float start;
                        float to = from + config->worldStep;

                        if (to >= actor->endTime) {
                            to = actor->endTime;
                            flags &= ~CHECK_WORLD;
                        }
                        start = speed * from;
                        AddScaled(&pos, &actor->origin, &actor->dir, start);
                        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&dist, &info, &pos, &actor->dir,
                                speed * to - start, 0x4868, 0x4000, 0, actor->ignore)) {
                            flags = (flags & ~CHECK_WORLD) | HAS_IMPACT;
                            actor->endTime = from + dist * config->invSpeed;
                        } else {
                            actor->worldTime = to;
                        }
                        worldWait = worldReload;
                    }
                }
                if (flags & CHECK_MOBYS) {
                    float from = actor->mobyTime;
                    float left = from - time;

                    if (left <= 0.0f || (mobyWait <= 0 && left < config->mobyEarly)) {
                        VEC3 pos;
                        CollSurfaceInfo info;
                        float dist;
                        Moby *hit;
                        float start, length;
                        float to = from + config->mobyStep;

                        if (to >= actor->endTime) {
                            to = actor->endTime;
                            flags &= ~(CHECK_WORLD | CHECK_MOBYS);
                        }
                        start = speed * from;
                        length = speed * to - start;
                        if (length > 0.0f) {
                            AddScaled(&pos, &actor->origin, &actor->dir, start);
                            if (MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi(&dist, &info, &hit, &pos, &actor->dir,
                                    length, config->mobyFlagsA, config->mobyFlagsB, actor->ignore)) {
                                flags = (flags & ~(CHECK_WORLD | CHECK_MOBYS)) | HAS_IMPACT;
                                actor->endTime = from + dist * config->invSpeed;
                                if (hit != 0) {
                                    Moby *target = hit;
                                    MobyType *type = target->type;

                                    if (type->hit != 0) {
                                        if (troupe->attackId != NO_ENEMY_ATTACK) {
                                            VEC4 hitPos;
                                            VEC4 hitDir;
                                            int result;
                                            float damage;
                                            int damageType, strength;

                                            hitPos.x = pos.x;
                                            hitPos.y = pos.y;
                                            hitPos.z = pos.z;
                                            hitPos.w = 1.0f;
                                            hitDir.x = actor->dir.x;
                                            hitDir.y = actor->dir.y;
                                            hitDir.z = actor->dir.z;
                                            hitDir.w = 1.0f;
                                            damage = GetAttackDamage(troupe->enemyId, troupe->attackId);
                                            damageType = GetAttackType(troupe->enemyId, troupe->attackId);
                                            strength = GetAttackStrength(troupe->enemyId, troupe->attackId);
                                            result = type->hit(target, damage, damageType, strength, &hitPos, &hitDir, troupe->owner);
                                            if (config->passThrough != 0)
                                                flags = result == 5 ? flags & ~HAS_IMPACT : flags;
                                        } else {
                                            VEC4 *point;
                                            VEC4 hitPos;
                                            VEC4 hitDir;
                                            int result;

                                            point = SetVec4(&hitPos, &pos, 1.0f);
                                            SetVec4(&hitDir, &actor->dir, 0.0f);
                                            result = DispatchHit(target, troupe->damageId, point, &hitDir, troupe->owner);
                                            if (config->passThrough != 0)
                                                flags = result == 5 ? flags & ~HAS_IMPACT : flags;
                                        }
                                        if (!(flags & HAS_IMPACT)) {
                                            SOUND_StopPositionalSound__FUib(actor->sound, 1);
                                            actor->sound = G_invalidSoundHandle;
                                        }
                                    }
                                }
                            } else {
                                actor->mobyTime = to;
                            }
                        }
                        mobyWait = mobyReload;
                    } else {
                        mobyWait--;
                    }
                }
                if ((flags & HAS_IMPACT) && actor->endTime - time <= config->timeStep) {
                    VEC3 pos;

                    AddScaled(&pos, &actor->origin, &actor->dir, actor->endTime * config->speed);
                    func_L01_124DE0(config, 1, &pos);
                    if (onImpact != 0)
                        onImpact(actor, troupe, &pos);
                    if (actor->sound != 0) {
                        SOUND_StopPositionalSound__FUib(actor->sound, 1);
                        actor->sound = G_invalidSoundHandle;
                    }
                    flags &= ~HAS_IMPACT;
                }
                actor->flags = (unsigned char)flags;
                actor = (LASERBOLTBASE_Actor *)((char *)actor + actorSize);
            } else {
                LASERBOLTBASE_ActorDestroy__FP19LASERBOLTBASE_ActorPC20LASERBOLTBASE_Config(actor, config);
                end = (LASERBOLTBASE_Actor *)((char *)end - actorSize);
                if (actor == end)
                    break;
                memcpy(actor, end, actorSize);
            }
        } while (actor != end);
        block->count = ((char *)end - block->actors) / actorSize;
    }
}
