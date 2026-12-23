/* Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration of the projectile attack and starts its delay.
 */

typedef struct AnimData {
    int anim;
} AnimData;

typedef struct FireConfig {
    AnimData *aim;              /* 0x00 */
    AnimData *charge;           /* 0x04 */
    unsigned char timedCharge;  /* 0x08 */
    AnimData *fire;             /* 0x0C */
    AnimData *recover;          /* 0x10 */
    unsigned char shotCount;    /* 0x14 */
    float *shotTimes;           /* 0x18 */
    AnimData *start;            /* 0x1C */
} FireConfig;

typedef struct FireParams {
    float chargeTime;           /* 0x00 */
    float delay;                /* 0x04 */
    float offscreenTime;        /* 0x08 */
    float maxRange;             /* 0x0C */
    float minRange;             /* 0x10 */
    unsigned char volleys;      /* 0x14 */
    unsigned char waitForAim;   /* 0x15 */
    unsigned char trackCharge;  /* 0x16 */
    unsigned char trackFire;    /* 0x17 */
} FireParams;

typedef struct FireData {
    float timer;                /* 0x00 */
    unsigned char substate;     /* 0x04 */
    unsigned char shot;         /* 0x05 */
    unsigned int flags;         /* 0x08 */
    unsigned char done;         /* 0x0C */
    float field_10;             /* 0x10 */
    float field_14;             /* 0x14 */
    int pad_18;
    unsigned char aimed;        /* 0x1C */
} FireData;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct BehaviorContext {
    char pad_00[0xC];
    FireData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} BehaviorContext;

typedef struct ArenaFireProjectile {
    void *owner;                /* 0x00 */
    BehaviorContext *context;   /* 0x04 */
    void *vtable;               /* 0x08 */
    unsigned char field_0C;     /* 0x0C */
    const FireConfig *config;   /* 0x10 */
    const FireParams *params;   /* 0x14 */
    float delay;                /* 0x18 */
    float offscreenTime;        /* 0x1C */
} ArenaFireProjectile;

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(ArenaFireProjectile *self, const FireConfig *config, const FireParams *params, unsigned char flag)
{
    self->config = config;
    self->field_0C = flag;
    self->params = params;
    self->delay = params->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    self->offscreenTime = 0.0f;
}
