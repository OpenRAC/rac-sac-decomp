/* PostAnimCallback__18Lvl01TankAttackNewP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears one flag bit of the tank, moves the muzzle position to the gun bone and
 * draws the muzzle flash there.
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

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct GunConfig {
    char pad_00[0x24];
    VEC3 muzzleOffset;              /* 0x24 */
    unsigned int bone;              /* 0x30 */
} GunConfig;

typedef struct MuzzleFlashParams MuzzleFlashParams;

extern const GunConfig D_L01_002ACA58;
extern const MuzzleFlashParams D_L01_002AC898;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag1, int flag2);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern void MuzzleFlash_Render__FPC11MuzzleFlashPC4VEC3PC17MuzzleFlashParams(const MuzzleFlash *flash, const VEC3 *pos, const MuzzleFlashParams *params);

void PostAnimCallback__18Lvl01TankAttackNewP4Moby(Lvl01TankAttackNew *self, Moby *moby)
{
    TankAttackData *data = self->brain->data;
    MATRIX4 bone;

    moby->flags &= ~0x40000;
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, D_L01_002ACA58.bone, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&data->muzzle, &bone, &D_L01_002ACA58.muzzleOffset);
    MuzzleFlash_Render__FPC11MuzzleFlashPC4VEC3PC17MuzzleFlashParams(&data->flash, &data->muzzle, &D_L01_002AC898);
}
