/* Update__14Lvl01TankSnipef -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the tank's detection and its shot, feeds the energy charge at the muzzle
 * until the shot leaves, and counts down the frames of the tank's timer.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AlertInfo {
    void *data;             /* 0x00 */
    const void *config;     /* 0x04 */
    struct Moby *observer;  /* 0x08 */
} AlertInfo;

typedef struct Moby {
    float matrix[4][4];     /* 0x00 */
} Moby;

typedef struct EnergyChargeGroup {
    int unk_00;
} EnergyChargeGroup;

typedef struct TankAttackData {
    char pad_00[0x4];
    VEC3 muzzle;            /* 0x04 */
    char pad_10[0x8];
    int timer;              /* 0x18 */
    char pad_1C[0x20];
    EnergyChargeGroup charge; /* 0x3C */
} TankAttackData;

typedef struct StateMachine {
    char pad_00[0xC];
    TankAttackData *owner;  /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct ProjectileConfig {
    char pad_00[0x8];
    const float *fireTime;  /* 0x08 */
} ProjectileConfig;

typedef struct TankSnipe {
    char pad_00[0x4];
    StateMachine *machine;  /* 0x04 */
    char pad_08[0x4];
    const ProjectileConfig *config; /* 0x0C */
    char pad_10[0x8];
    AlertInfo *alert;       /* 0x18 */
} TankSnipe;

struct EnergyEmitterConfig;

extern const struct EnergyEmitterConfig D_L01_002ACBB8;
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *observer, Moby *moby, const void *config, void *data, const void *matrix, unsigned int level);
extern void Update__17FireProjectileLOSf(TankSnipe *self, float dt);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const struct EnergyEmitterConfig *config, float charge, const VEC3 *pos);

void Update__14Lvl01TankSnipef(TankSnipe *self, float dt)
{
    Moby *moby = self->machine->moby;
    AlertInfo *alert = self->alert;
    TankAttackData *attack;
    float time;
    float fireTime;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
        alert->observer, moby, alert->config, alert->data, moby, 2);
    Update__17FireProjectileLOSf(self, dt);
    attack = self->machine->owner;
    time = MOBY_GetMobyAnimTime__FPC4Moby(self->machine->moby);
    fireTime = *self->config->fireTime;
    if (time < fireTime) {
        EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(
            &attack->charge, &D_L01_002ACBB8, time / fireTime, &attack->muzzle);
    }
    attack->timer--;
}
