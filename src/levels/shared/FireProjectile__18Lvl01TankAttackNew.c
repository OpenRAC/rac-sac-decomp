/* FireProjectile__18Lvl01TankAttackNew -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the tank's shot along the aiming laser with a muzzle flash and ends the
 * energy charge and laser effects. The new shot that the fire call returns is
 * not used.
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

typedef struct MuzzleFlashParams MuzzleFlashParams;

extern const MuzzleFlashParams D_L01_002AC898;

extern Moby *Lvl01TankShot_Fire__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *from, const VEC3 *to);
extern void MuzzleFlash_Create__FP11MuzzleFlashPC17MuzzleFlashParams(MuzzleFlash *flash, const MuzzleFlashParams *params);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);

void FireProjectile__18Lvl01TankAttackNew(Lvl01TankAttackNew *self)
{
    TankAttackData *data = self->brain->data;

    Lvl01TankShot_Fire__FP4MobyPC4VEC3T1(self->brain->moby, &data->muzzle, &data->target);
    MuzzleFlash_Create__FP11MuzzleFlashPC17MuzzleFlashParams(&data->flash, &D_L01_002AC898);
    PAR_DestroyGroup__FP9PAR_Group(&data->charge);
    PAR_DestroyGroup__FP9PAR_Group(&data->laser);
}
