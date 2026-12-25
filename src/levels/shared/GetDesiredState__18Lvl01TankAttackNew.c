/* GetDesiredState__18Lvl01TankAttackNew -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state that follows the tank's attack. At alert level 3 the base
 * attack decides first; when it stays in this state, the target must also be
 * inside the controller's trigger. In every other case the state machine's
 * default applies.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MuzzleFlash {
    int framesLeft;                 /* 0x00 */
    char pad_04[0x20];
} MuzzleFlash;

typedef struct EnergyChargeGroup {
    char pad_00[0x28];
} EnergyChargeGroup;

typedef struct DustyLaserGroup {
    char pad_00[0x14];
    const void *config;             /* 0x14 */
    unsigned char unk_18;
    unsigned char unk_19;
} DustyLaserGroup;

typedef struct TankAttackData {
    int unk_00;
    MuzzleFlash flash;              /* 0x04 */
    VEC3 muzzle;                    /* 0x28 */
    VEC3 target;                    /* 0x34 */
    EnergyChargeGroup charge;       /* 0x40 */
    DustyLaserGroup laser;          /* 0x68 */
} TankAttackData;

typedef struct AnimState {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimState;

typedef struct Moby {
    char matrix[0x30];              /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    struct TankParams *params;      /* 0x54 */
    struct TankState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct TankBrain {
    char pad_00[0xC];
    TankAttackData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} TankBrain;

typedef struct AttackTiming {
    float fireTime;                 /* 0x00 */
} AttackTiming;

typedef struct AttackConfig {
    char pad_00[8];
    const AttackTiming *timing;     /* 0x08 */
} AttackConfig;

typedef struct Lvl01TankAttackNew {
    void *next;                     /* 0x00 */
    TankBrain *brain;               /* 0x04 */
    const void *vtable;             /* 0x08 */
    const AttackConfig *config;     /* 0x0C */
    char pad_10[4];
    int cooldown;                   /* 0x14 */
} Lvl01TankAttackNew;

typedef struct AlertData {
    char pad_00[0x10];
    int level;                      /* 0x10 */
} AlertData;

struct TankState {
    char pad_00[0x48];
    AlertData *alert;               /* 0x48 */
};

typedef struct ControllerParams {
    const void *trigger;            /* 0x00 */
} ControllerParams;

typedef struct Controller {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
} Controller;

struct TankParams {
    char pad_00[0x34];
    Controller *controller;         /* 0x34 */
};

extern void *GetDesiredStateDefault__12StateMachine(TankBrain *self);
extern void *GetDesiredState__19BasicFireProjectile(Lvl01TankAttackNew *self);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);

static __inline__ int IsAtLevel(const AlertData *alert, int level)
{
    return alert->level == level;
}

void *GetDesiredState__18Lvl01TankAttackNew(Lvl01TankAttackNew *self)
{
    Moby *moby = self->brain->moby;
    struct TankParams *params = moby->params;
    ControllerParams *controller;
    void *state;

    if (!IsAtLevel(moby->state->alert, 3)) {
        return GetDesiredStateDefault__12StateMachine(self->brain);
    }
    state = GetDesiredState__19BasicFireProjectile(self);
    if (state != self) {
        return state;
    }
    controller = params->controller->params;
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(controller->trigger, ENEMYTARGET_GetTargetPos__FUi(0))) {
        return self;
    }
    return GetDesiredStateDefault__12StateMachine(self->brain);
}
