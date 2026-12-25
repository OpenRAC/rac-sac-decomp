/* GetFirePos__22FireProjectileWithTurnP4VEC3b -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point the projectile leaves from, taken from a bone or from the configuration,
 * either as a world position or only turned like the moby.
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

typedef struct MATRIX3 {
    float m[3][4];
} MATRIX3;

extern void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *out, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const void *matrix);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *matrix, const VEC3 *v);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GetFirePos__22FireProjectileWithTurnP4VEC3b(FireProjectileWithTurn *self, VEC3 *out, int world)
{
    const FireProjectileWithTurnConfig *config = self->config;
    Moby *moby = self->machine->moby;

    if (config->bone != -1)
        MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(moby, out, config->bone);
    else
        CopyVec3(out, &config->firePos);
    if (world) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(out, moby, out);
    } else {
        MATRIX3 rotation;

        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, moby);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(out, &rotation, out);
    }
}
