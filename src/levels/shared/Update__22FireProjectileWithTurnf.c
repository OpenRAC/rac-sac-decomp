/* Update__22FireProjectileWithTurnf -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the substates of the attack: it waits for the turn, aims, charges, fires its shots
 * at their times in the animation, as often as asked, and recovers.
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

enum {
    SUBSTATE_TURN,
    SUBSTATE_AIM,
    SUBSTATE_FIRE,
    SUBSTATE_CHARGE,
    SUBSTATE_RECOVER
};

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern void ChangeSubstate__22FireProjectileWithTurnUi(FireProjectileWithTurn *self, unsigned int substate);

void Update__22FireProjectileWithTurnf(FireProjectileWithTurn *self, float dt)
{
    FireProjectileWithTurnData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    self->delay = self->params->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    switch (data->substate) {
    case SUBSTATE_TURN:
        if (data->facing) {
            if (self->config->aimAnim != -1)
                ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_AIM);
            else if (self->config->chargeAnim != -1)
                ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_CHARGE);
            else
                ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_FIRE);
        }
        break;
    case SUBSTATE_AIM:
        if (self->params->turnWhileAiming)
            data->facing = 0;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (self->config->chargeAnim != -1)
                ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_CHARGE);
            else
                ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_FIRE);
        }
        break;
    case SUBSTATE_CHARGE:
        if (self->params->turnWhileAiming)
            data->facing = 0;
        data->flags |= 8;
        if (self->config->chargeTimed) {
            data->timer += dt;
            if (data->timer > self->params->chargeTime)
                ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_FIRE);
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_FIRE);
        }
        break;
    case SUBSTATE_FIRE:
        if (self->params->turnWhileFiring)
            data->facing = 0;
        if (data->shot < self->config->shotCount) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= self->config->shotTimes[data->shot]) {
                data->flags |= 2;
                data->shot++;
            }
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->timer += 1.0f;
            if (data->timer >= (float)self->params->repeatCount) {
                if (self->config->aimAnim != -1)
                    ChangeSubstate__22FireProjectileWithTurnUi(self, SUBSTATE_RECOVER);
                else
                    data->done = 1;
            } else {
                data->shot = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->fireAnim, 0.125f, 0, 1, 0.0f);
                moby->sub->speed = self->config->fireSpeed;
            }
        }
        break;
    case SUBSTATE_RECOVER:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            data->done = 1;
        break;
    }
}
