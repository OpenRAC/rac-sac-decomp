/* TrackToTarget__22FireProjectileWithTurnPC4VEC3P4VEC3T2 -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point the projectile leaves from and its direction to the target, and turns
 * the moby that way while the attack allows it. Once the moby faces the target this is noted;
 * until then the turn animation plays. The position of the moby is first stored in the local
 * fire point, whose components are then overwritten by the sum with the offset.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MobySub {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} MobySub;

typedef struct Moby {
    float right[4];                         /* 0x00 */
    float up[4];                            /* 0x10 */
    float forward[4];                       /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0xC];
    MobySub *sub;                           /* 0x48 */
} Moby;

typedef struct SpringParams {
    float unk_00, unk_04;
} SpringParams;

typedef struct TurnSettings {
    char pad_00[0xC];
    SpringParams spring;                    /* 0x0C */
} TurnSettings;

typedef struct FireProjectileWithTurnConfig {
    int aimAnim;                            /* 0x00 */
    int chargeAnim;                         /* 0x04 */
    unsigned char chargeTimed;              /* 0x08 */
    int fireAnim;                           /* 0x0C */
    int recoverAnim;                        /* 0x10 */
    unsigned char shotCount;                /* 0x14 */
    const float *shotTimes;                 /* 0x18 */
    int turnAnim;                           /* 0x1C */
    const TurnSettings *turn;               /* 0x20 */
    VEC3 firePos;                           /* 0x24 */
    int bone;                               /* 0x30 */
    float aimSpeed;                         /* 0x34 */
    float chargeSpeed;                      /* 0x38 */
    float fireSpeed;                        /* 0x3C */
    float recoverSpeed;                     /* 0x40 */
    float projectileSpeed;                  /* 0x44 */
    float minLead;                          /* 0x48 */
    float maxLead;                          /* 0x4C */
} FireProjectileWithTurnConfig;

typedef struct FireProjectileWithTurnParams {
    float chargeTime;                       /* 0x00 */
    float delay;                            /* 0x04 */
    float maxDistance;                      /* 0x08 */
    float minDistance;                      /* 0x0C */
    unsigned char repeatCount;              /* 0x10 */
    unsigned char turnFirst;                /* 0x11 */
    unsigned char turnWhileAiming;          /* 0x12 */
    unsigned char turnWhileFiring;          /* 0x13 */
    float facingCos;                        /* 0x14 */
    unsigned char predict;                  /* 0x18 */
} FireProjectileWithTurnParams;

typedef struct FireProjectileWithTurnData {
    float timer;                            /* 0x00 */
    unsigned char substate;                 /* 0x04 */
    unsigned char shot;                     /* 0x05 */
    unsigned int flags;                     /* 0x08 */
    unsigned char done;                     /* 0x0C */
    VEC2 turnVelocity;                      /* 0x10 */
    unsigned char facing;                   /* 0x18 */
} FireProjectileWithTurnData;

typedef struct StateMachine {
    int unk_00;                             /* 0x00 */
    struct FireProjectileWithTurn *current; /* 0x04 */
    int unk_08;                             /* 0x08 */
    FireProjectileWithTurnData *data;       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct FireProjectileWithTurn {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const struct FireVTable *vtable;        /* 0x08 */
    const FireProjectileWithTurnConfig *config; /* 0x0C */
    const FireProjectileWithTurnParams *params; /* 0x10 */
    float delay;                            /* 0x14 */
} FireProjectileWithTurn;

extern float sqrtf(float x);
extern void GetFirePos__22FireProjectileWithTurnP4VEC3b(FireProjectileWithTurn *self, VEC3 *out, int world);
extern void GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(void *matrix, VEC2 *velocity, const VEC2 *dir, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    SetVec3(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives the unit vector of in; fails when it has no length. */
static __inline__ unsigned char NormalizeVec3(VEC3 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    SetVec3(out, scale * in->x, scale * in->y, scale * in->z);
    return 1;
}

/* The same for the ground components of a vector. */
static __inline__ unsigned char GroundDirection(VEC2 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->z * in->z;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->z;
    return 1;
}

void TrackToTarget__22FireProjectileWithTurnPC4VEC3P4VEC3T2(FireProjectileWithTurn *self, const VEC3 *targetPos, VEC3 *pos, VEC3 *dir)
{
    FireProjectileWithTurnData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    VEC3 target;
    VEC3 offset;
    VEC3 firePos;
    VEC2 ground;

    SetVec3(&target, targetPos->x, targetPos->y, targetPos->z);
    GetFirePos__22FireProjectileWithTurnP4VEC3b(self, &offset, 0);
    CopyVec3(&firePos, &moby->pos);
    AddVec3(&firePos, &firePos, &offset);
    if (pos != 0)
        CopyVec3(pos, &firePos);
    SubVec3(&target, &target, &offset);
    SubVec3(dir, &target, &moby->pos);
    if (!NormalizeVec3(dir, dir))
        return;
    if (!GroundDirection(&ground, dir))
        return;
    if ((self->params->turnFirst && !data->facing)
        || (data->facing && ground.x * moby->forward[0] + ground.y * moby->forward[2] >= self->params->facingCos + (1.0f - self->params->facingCos) * 0.5f)) {
        GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(moby, &data->turnVelocity, &ground, &self->config->turn->spring);
        MOBY_Moved__FP4Moby(moby);
        if (ground.x * moby->forward[0] + ground.y * moby->forward[2] >= self->params->facingCos) {
            data->facing = 1;
        } else if (self->config->turnAnim != -1 && MOBY_GetMobyAnim__FPC4Moby(moby) != self->config->turnAnim) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
        }
    }
}
