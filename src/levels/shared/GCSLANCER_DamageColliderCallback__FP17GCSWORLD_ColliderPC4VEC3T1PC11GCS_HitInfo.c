/* GCSLANCER_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a hit between the shield and the hull of the actor that owns the
 * collider and flashes the shield.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { MATRIX3 rotation; VEC3 pos; } MATRIX43;

typedef struct GCSLANCER_Type {
    char pad_00[0x14];
    float maxSpeed;                         /* 0x014 */
    float acceleration;                     /* 0x018 */
    char pad_1C[0x0C];
    float engineScale;                      /* 0x028 */
    char pad_2C[0xE0];
    float shieldScale;                      /* 0x10C */
} GCSLANCER_Type;

typedef struct GCSWORLD_Collider { char pad_00[0x74]; } GCSWORLD_Collider;
typedef struct GCSSHIELD_Effect { char pad_00[0x8C]; } GCSSHIELD_Effect;
typedef struct GCSLASER_Instance { char pad_00[0x04]; } GCSLASER_Instance;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    VEC3 direction;                         /* 0x008 */
    float speed;                            /* 0x014 */
    float timer;                            /* 0x018 */
    char pad_01C[0x2C];
    MATRIX43 local;                         /* 0x048 */
    MATRIX43 world;                         /* 0x078 */
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    unsigned char flags_C4;                 /* 0x0C4 */
    unsigned char flags_C5;                 /* 0x0C5 */
    char pad_0C6[0x136];
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    char pad_210[0x04];
    float health;                           /* 0x214 */
    float shield;                           /* 0x218 */
    float armor;                            /* 0x21C */
    float turnSpeed;                        /* 0x220 */
    GCSLANCER_Type *type;                   /* 0x224 */
    GCSWORLD_Collider collider;             /* 0x228 */
    float engine;                           /* 0x29C */
    GCSSHIELD_Effect shieldEffect;          /* 0x2A0 */
    GCSLASER_Instance laser;                /* 0x32C */
} GCSLANCER_Actor;

typedef struct GCS_HitInfo {
    int kind;                               /* 0x00 */
    float damage;                           /* 0x04 */
} GCS_HitInfo;

extern char g_gcslancer_shield_type[];

extern void GCSSHIELD_Damage__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypef(GCSSHIELD_Effect *effect, const void *type, float level);

#define ACTOR_FROM_COLLIDER(c) ((GCSLANCER_Actor *)((char *)(c) - (int)&((GCSLANCER_Actor *)0)->collider))

static __inline__ float ClampPositive(float value)
{
    return (value + __builtin_fabsf(value)) * 0.5f;
}

void GCSLANCER_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo(GCSWORLD_Collider *collider, const VEC3 *pos, const VEC3 *dir, const GCS_HitInfo *hit)
{
    GCSLANCER_Actor *actor = ACTOR_FROM_COLLIDER(collider);
    float piercing = 0.0f;
    float damage;

    if (hit->kind == 1)
        piercing = 0.5f;
    damage = piercing * hit->damage;
    actor->shield -= (1.0f - piercing) * hit->damage;
    if (actor->shield < 0.0f) {
        damage -= actor->shield;
        actor->shield = 0.0f;
    }
    GCSSHIELD_Damage__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypef(&actor->shieldEffect, g_gcslancer_shield_type, actor->shield * actor->type->shieldScale);
    actor->health -= damage;
    actor->armor = ClampPositive(actor->armor - damage);
}
