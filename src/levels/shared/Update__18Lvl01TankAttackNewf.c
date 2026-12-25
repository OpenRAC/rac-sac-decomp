/* Update__18Lvl01TankAttackNewf -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the tank towards its navigation target, grows the energy charge until the
 * shot, counts the muzzle flash down and has the player's position set before
 * the tank is drawn. The result of registering that callback is not used.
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

typedef struct EnergyEmitterConfig EnergyEmitterConfig;

typedef struct TankAttackData {
    int unk_00;
    MuzzleFlash flash;              /* 0x04 */
    VEC3 muzzle;                    /* 0x28 */
    VEC3 target;                    /* 0x34 */
    EnergyChargeGroup charge;       /* 0x40 */
    char laser[1];                  /* 0x68: a DustyLaserGroup */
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

typedef struct NavigateParams NavigateParams;

extern const NavigateParams D_L01_002AC9C0;
extern const EnergyEmitterConfig D_L01_002ACBB8;

extern void Update__19BasicFireProjectilef(Lvl01TankAttackNew *self, float dt);
extern void Navigate_TurnTowards__FP8NavigateP4MobyUiPC14NavigateParams(struct TankParams *navigate, Moby *moby, unsigned int target, const NavigateParams *params);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const EnergyEmitterConfig *config, float progress, const VEC3 *pos);
extern void Lvl01Tank_SetPlayerPosition__FP4Moby(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), int stage);

void Update__18Lvl01TankAttackNewf(Lvl01TankAttackNew *self, float dt)
{
    Moby *moby;
    TankAttackData *data;
    float time;
    float fireTime;

    Update__19BasicFireProjectilef(self, dt);
    moby = self->brain->moby;
    data = self->brain->data;
    Navigate_TurnTowards__FP8NavigateP4MobyUiPC14NavigateParams(moby->params, moby, 0, &D_L01_002AC9C0);
    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    fireTime = self->config->timing->fireTime;
    if (time < fireTime) {
        EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&data->charge, &D_L01_002ACBB8, time / fireTime, &data->muzzle);
    }
    data->flash.framesLeft--;
    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(moby, Lvl01Tank_SetPlayerPosition__FP4Moby, 1);
}
