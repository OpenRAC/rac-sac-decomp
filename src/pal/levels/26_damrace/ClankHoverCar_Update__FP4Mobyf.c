/* ClankHoverCar_Update__FP4Mobyf -- 572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the hover car for one frame: motion, jump, animation, collision and
 * landing sound, then its orientation, camera, weapons, scale and spin.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;

typedef struct HoverCarVars {
    VEC3 up;                    /* 0x00 */
    char pad_0C[0x12];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0x25];
    VEC3 velocity;              /* 0x44 */
    char pad_50[0x24];
    int flags;                  /* 0x74 */
    char pad_78[0x180];
    float spinTime;             /* 0x1F8 */
    unsigned char onRails;      /* 0x1FC */
} HoverCarVars;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    HoverCarVars *vars;         /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE g_l09rSoundHandle[];
extern float G_cvhScale;
extern void ClankHoverCar_UpdateMotion__FP4MobyP4VEC3(Moby *moby, VEC3 *look);
extern void ClankVehicleHover_UpdateJump__FP4Moby(Moby *moby);
extern void ClankVehicleHover_UpdateAnim__FP4Moby(Moby *moby);
extern int ClankVehicle_Collision__FP4MobyPb(Moby *moby, unsigned char *hit);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void ClankVehicle_UpdateCamera__FP4Moby(Moby *moby);
extern void ClankVehicle_UpdatePredictor__FP4Moby(Moby *moby);
extern void VehicleSection_UpdateActive__FP4Moby(Moby *moby);
extern void ClankVehicleHover_UpdateWeapons__FP4Mobyb(Moby *moby, int active);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void ClankVehicle_Moved__FP4Moby(Moby *moby);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void ClankVehicleHover_MoveSkybox__FP4Moby(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), int stage);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

static __inline__ void SetVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVec(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

void ClankHoverCar_Update__FP4Mobyf(Moby *moby, float dt)
{
    HoverCarVars *vars = moby->vars;
    VEC3 look;
    unsigned char wasOnGround;

    SetVec(&vars->velocity, 0.0f, 0.0f, 0.0f);
    ClankHoverCar_UpdateMotion__FP4MobyP4VEC3(moby, &look);
    wasOnGround = vars->onGround;
    if (!vars->onRails || !wasOnGround)
        ClankVehicleHover_UpdateJump__FP4Moby(moby);
    ClankVehicleHover_UpdateAnim__FP4Moby(moby);
    if (vars->onRails) {
        if (vars->onGround) {
            vars->velocity.y = 0.0f;
        } else if (moby->matrix.pos.y <= 0.0f) {
            moby->matrix.pos.y = 0.0f;
            vars->onGround = 1;
            vars->velocity.y = 0.0f;
        }
        vars->velocity.x = 0.0f;
        AddVec(&moby->matrix.pos, &vars->velocity);
    } else {
        ClankVehicle_Collision__FP4MobyPb(moby, 0);
    }
    if (!wasOnGround && vars->onGround)
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(g_l09rSoundHandle, 12), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->matrix.left, &moby->matrix.at, &vars->up, &look);
    CopyVec(&moby->matrix.up, &vars->up);
    ClankVehicle_UpdateCamera__FP4Moby(moby);
    ClankVehicle_UpdatePredictor__FP4Moby(moby);
    VehicleSection_UpdateActive__FP4Moby(moby);
    ClankVehicleHover_UpdateWeapons__FP4Mobyb(moby, 1);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, G_cvhScale, G_cvhScale, G_cvhScale);
    ClankVehicle_Moved__FP4Moby(moby);
    if (vars->spinTime > 0.0f) {
        VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(&moby->matrix, vars->spinTime * 15.707963f);
        vars->spinTime += 1.0f / 25.0f;
        if (vars->spinTime > 2.0f) {
            vars->spinTime = 0.0f;
            vars->flags &= ~1;
        }
    }
    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(moby, ClankVehicleHover_MoveSkybox__FP4Moby, 0);
}
