/* Update__19ArenaFireProjectilef -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the projectile attack through aiming, charging, firing its volleys
 * and recovering, and marks it done at the end.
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
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void CountUpTimer__13ArenaBehaviorPff(ArenaFireProjectile *self, float *timer, float elapsed);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaFireProjectile *self, const AnimData *anim, int restart, int loop, float time);
extern void ChangeSubstate__19ArenaFireProjectileUi(ArenaFireProjectile *self, unsigned int substate);
extern void Update__13ArenaBehaviorf(ArenaFireProjectile *self, float dt);

void Update__19ArenaFireProjectilef(ArenaFireProjectile *self, float dt)
{
    FireData *data = self->context->data;
    Moby *moby = self->context->moby;

    self->delay = self->params->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    switch (data->substate) {
    case 0:
        if (data->aimed) {
            if (self->config->aim->anim != -1)
                ChangeSubstate__19ArenaFireProjectileUi(self, 1);
            else if (self->config->charge->anim != -1)
                ChangeSubstate__19ArenaFireProjectileUi(self, 3);
            else
                ChangeSubstate__19ArenaFireProjectileUi(self, 2);
        }
        break;
    case 1:
        if (self->params->trackCharge)
            data->aimed = 0;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (self->config->charge->anim != -1)
                ChangeSubstate__19ArenaFireProjectileUi(self, 3);
            else
                ChangeSubstate__19ArenaFireProjectileUi(self, 2);
        }
        break;
    case 3:
        if (self->params->trackCharge)
            data->aimed = 0;
        data->flags |= 8;
        if (self->config->timedCharge) {
            CountUpTimer__13ArenaBehaviorPff(self, &data->timer, dt);
            if (data->timer > self->params->chargeTime)
                ChangeSubstate__19ArenaFireProjectileUi(self, 2);
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__19ArenaFireProjectileUi(self, 2);
        }
        break;
    case 2:
        if (self->params->trackFire)
            data->aimed = 0;
        if (data->shot < self->config->shotCount) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= self->config->shotTimes[data->shot]) {
                data->flags |= 2;
                data->shot++;
            }
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->timer += 1.0f;
            if (data->timer >= (float)self->params->volleys) {
                if (self->config->recover->anim != -1)
                    ChangeSubstate__19ArenaFireProjectileUi(self, 4);
                else
                    data->done = 1;
            } else {
                data->shot = 0;
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->fire, 0, 1, 0.0f);
            }
        }
        break;
    case 4:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            data->done = 1;
        break;
    }
    Update__13ArenaBehaviorf(self, dt);
}
