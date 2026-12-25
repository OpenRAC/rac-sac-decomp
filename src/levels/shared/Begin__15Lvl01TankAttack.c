/* Begin__15Lvl01TankAttack -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the tank's attack: slows its animation, places the muzzle at the tank
 * and creates the energy charge effect.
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

extern const EnergyChargeConfig D_L01_002ACB88;
typedef struct ParticleSystem {
    int id;                         /* 0x00 */
} ParticleSystem;

extern ParticleSystem D_L01_0026C4C8;

extern void Begin__17FireProjectileLOS(Lvl01TankAttack *self);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(EnergyChargeGroup *group, const EnergyChargeConfig *config, int system);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__15Lvl01TankAttack(Lvl01TankAttack *self)
{
    TankAttackData *data;
    Moby *moby;

    Begin__17FireProjectileLOS(self);
    data = self->brain->data;
    data->flash.framesLeft = 0;
    moby = self->brain->moby;
    moby->anim->rate = 0.667f;
    CopyVec3(&data->muzzle, &moby->pos);
    EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(&data->charge, &D_L01_002ACB88, D_L01_0026C4C8.id);
}
