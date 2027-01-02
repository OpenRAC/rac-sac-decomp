/* NightWatchmanShared_AimArm__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Points the flashlight arm: eases it back to rest while the light is off,
 * otherwise turns it from the current place of the arm bone.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct QUAT {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} QUAT;

typedef struct WatchmanVars {
    char pad_00[0x34];
    float armSpeed;                         /* 0x34 */
    char pad_38[0x20];
    QUAT armAim;                            /* 0x58 */
    char pad_68[0x10];
    unsigned char lightOn;                  /* 0x78 */
} WatchmanVars;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x0C];
    struct ApeObj *object;                  /* 0x4C */
    char pad_50[8];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

extern const QUAT D_L01_003AAD30;

extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void Sync__6ApeObjbT1(struct ApeObj *self, int a, int b);
extern void MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(const Moby *self, MATRIX4 *out, unsigned int bone);
extern void NightWatchmanShared_AimArm__FP4MobyPC7MATRIX4(Moby *moby, const MATRIX4 *bone);

void NightWatchmanShared_AimArm__FP4Moby(Moby *moby)
{
    WatchmanVars *vars = moby->vars;
    MATRIX4 bone;

    if (!vars->lightOn) {
        MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&vars->armAim, &vars->armSpeed, &D_L01_003AAD30, 12.0f * (1.0f / 50.0f), 0.818730772f);
    } else {
        Sync__6ApeObjbT1(moby->object, 0, 1);
        MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(moby, &bone, 13);
        NightWatchmanShared_AimArm__FP4MobyPC7MATRIX4(moby, &bone);
    }
}
