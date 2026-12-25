/* Update__15Lvl01TankAttackf -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the player's detection and the projectile state, turns the tank towards
 * the player, grows the energy charge until the shot and counts the muzzle flash
 * down. The value returned by the detection update is not used.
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
    VEC3 muzzle;                    /* 0x04 */
    char pad_10[8];
    MuzzleFlash flash;              /* 0x18 */
    EnergyChargeGroup charge;       /* 0x3C */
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

typedef struct Lvl01TankAttack {
    void *next;                     /* 0x00 */
    TankBrain *brain;               /* 0x04 */
    const void *vtable;             /* 0x08 */
    const AttackConfig *config;     /* 0x0C */
    char pad_10[8];
    struct AlertInfo *alert;        /* 0x18 */
} Lvl01TankAttack;

typedef struct AlertInfo {
    void *data;                     /* 0x00 */
    const void *config;             /* 0x04 */
    Moby *moby;                     /* 0x08 */
} AlertInfo;

struct TankParams {
    char pad_00[8];
    float turnAngle;                /* 0x08 */
    float turnSpeed;                /* 0x0C */
};

typedef struct SpringParams SpringParams;

extern const SpringParams D_L01_002AC9CC;
extern const EnergyEmitterConfig D_L01_002ACBB8;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *enemy, const void *config, void *data, const void *matrix, unsigned int level);
extern void Update__17FireProjectileLOSf(Lvl01TankAttack *self, float dt);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(void *matrix, float *angle, float *speed, unsigned int target, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const EnergyEmitterConfig *config, float progress, const VEC3 *pos);

void Update__15Lvl01TankAttackf(Lvl01TankAttack *self, float dt)
{
    AlertInfo *alert = self->alert;
    Moby *enemy = self->brain->moby;
    Moby *moby;
    TankAttackData *data;
    float time;
    float fireTime;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(alert->moby, enemy, alert->config, alert->data, enemy->matrix, 2);
    Update__17FireProjectileLOSf(self, dt);
    moby = self->brain->moby;
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(moby->matrix, &moby->params->turnAngle, &moby->params->turnSpeed, 0, &D_L01_002AC9CC);
    MOBY_Moved__FP4Moby(moby);
    data = self->brain->data;
    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    fireTime = self->config->timing->fireTime;
    if (time < fireTime) {
        EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&data->charge, &D_L01_002ACBB8, time / fireTime, &data->muzzle);
    }
    data->flash.framesLeft--;
}
