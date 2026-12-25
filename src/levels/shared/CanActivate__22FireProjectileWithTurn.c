/* CanActivate__22FireProjectileWithTurn -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the attack may start: its delay is over and the target lies between the
 * two distances of the attack, measured on the ground.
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

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *out);

int CanActivate__22FireProjectileWithTurn(FireProjectileWithTurn *self)
{
    if (self->delay <= 0.0f) {
        Moby *moby = self->machine->moby;
        VEC3 target;
        float dx, dz, distSq;

        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
        dx = target.x - moby->pos.x;
        dz = target.z - moby->pos.z;
        distSq = dx * dx + dz * dz;
        return distSq < self->params->maxDistance * self->params->maxDistance
            && distSq > self->params->minDistance * self->params->minDistance;
    }
    return 0;
}
