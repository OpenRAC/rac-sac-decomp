/* Begin__18Lvl01TankAttackNew -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the tank's attack: slows its animation, places the muzzle at the tank
 * and creates the energy charge and aiming laser effects.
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

typedef struct EnergyChargeConfig EnergyChargeConfig;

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

struct TankParams {
    char pad_00[0x1C];
    int unk_1C;
    int unk_20;
    int unk_24;
};

typedef struct DustyLaserConfig DustyLaserConfig;

extern const EnergyChargeConfig D_L01_002ACB88;
extern const DustyLaserConfig D_L01_002AC8C8;
typedef struct ParticleSystem {
    int id;                         /* 0x00 */
} ParticleSystem;

extern ParticleSystem D_L01_0026C4C8;
extern ParticleSystem D_L01_0026C4D0;

extern void Begin__19BasicFireProjectile(Lvl01TankAttackNew *self);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(EnergyChargeGroup *group, const EnergyChargeConfig *config, int system);
extern void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(DustyLaserGroup *group, const DustyLaserConfig *config, int system);
extern void DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(DustyLaserGroup *group, const VEC3 *from, const VEC3 *to);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__18Lvl01TankAttackNew(Lvl01TankAttackNew *self)
{
    TankAttackData *data;
    Moby *moby;
    struct TankParams *params;
    DustyLaserGroup *laser;

    Begin__19BasicFireProjectile(self);
    data = self->brain->data;
    data->flash.framesLeft = 0;
    moby = self->brain->moby;
    moby->anim->rate = 0.667f;
    CopyVec3(&data->muzzle, &moby->pos);
    EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(&data->charge, &D_L01_002ACB88, D_L01_0026C4C8.id);
    params = moby->params;
    moby->flags |= 0x40000;
    params->unk_1C = 0;
    params->unk_24 = 0;
    params->unk_20 = 0;
    laser = &data->laser;
    DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(laser, &D_L01_002AC8C8, D_L01_0026C4D0.id);
    DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(laser, &data->muzzle, &data->target);
}
