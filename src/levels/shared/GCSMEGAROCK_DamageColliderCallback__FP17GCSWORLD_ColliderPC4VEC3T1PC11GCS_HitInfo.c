/* GCSMEGAROCK_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies a hit to the actor that owns the collider. A hit on one of the four turret
 * colliders also damages that turret and blows it off once its health is gone.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSMEGAROCK_Actor GCSMEGAROCK_Actor;

typedef struct GCSWORLD_Collider {
    int unk_00;
    GCSMEGAROCK_Actor *actor;   /* 0x04 */
} GCSWORLD_Collider;

typedef struct GCS_HitInfo {
    int unk_00;
    float damage;               /* 0x04 */
} GCS_HitInfo;

typedef struct Turret {
    float unk_00;
    char pad_04[0x28];
    unsigned char alive;        /* 0x2C */
    char pad_2D[3];
} Turret;

typedef struct TurretMotion {
    VEC3 velocity;              /* 0x00 */
    char pad_0C[0x28];
} TurretMotion;

struct GCSMEGAROCK_Actor {
    char pad_000[0x3A8];
    float health;               /* 0x3A8 */
    float unk_3AC;
    float unk_3B0;
    Turret turret[4];           /* 0x3B4 */
    char pad_474[0x24];
    TurretMotion motion[4];     /* 0x498 */
    char pad_568[0x10];
    float turretHealth[4];      /* 0x578 */
    char pad_588[0x20];
    GCSWORLD_Collider collider[5];  /* 0x5A8 */
};

extern void GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(GCSMEGAROCK_Actor *actor, unsigned int piece);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ int GetPieceTurret(int piece)
{
    return piece - 1;
}

/* Turret that carries a collider, -1 for none; collider 0 is the body. */
static __inline__ int GetTurret(GCSMEGAROCK_Actor *actor, GCSWORLD_Collider *collider)
{
    int turret = -1;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (&actor->collider[i] == collider) {
            turret = GetPieceTurret(i);
            break;
        }
    }
    return turret;
}

void GCSMEGAROCK_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo(GCSWORLD_Collider *collider, const VEC3 *pos, const VEC3 *dir, const GCS_HitInfo *hit)
{
    GCSMEGAROCK_Actor *actor = collider->actor;
    float left;
    int turret;

    left = actor->unk_3B0 - hit->damage * 0.5f;
    actor->unk_3B0 = left <= 0.0f ? 0.0f : left;

    turret = GetTurret(actor, collider);

    if (turret >= 0) {
        actor->turretHealth[turret] -= hit->damage;
        if (actor->turretHealth[turret] <= 0.0f && actor->turret[turret].alive) {
            actor->turret[turret].alive = 0;
            SetVec3(&actor->motion[turret].velocity, 0.0f, 0.0f, 0.0f);
            switch (turret) {
            case 0:
                GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 2);
                break;
            case 1:
                GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 11);
                break;
            case 2:
                GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 1);
                break;
            case 3:
                GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 3);
                break;
            }
        }
    }
    actor->health -= hit->damage;
}
