/* IsShotClear__21DroneStrafeController -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether nothing stands between the drone's muzzle and the player's aim
 * point, checked from the muzzle and from its mirror image on the other side.
 * The drone itself is left out of the collision while it looks.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct GridLink {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} GridLink;

typedef struct DroneState {
    char pad_00[8];
    GridLink link;                  /* 0x08 */
} DroneState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    DroneState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct StrafeConfig {
    char pad_00[0x18];
    VEC3 muzzle;                    /* 0x18 */
} StrafeConfig;

typedef struct StrafeController {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x34];
    const StrafeConfig *config;     /* 0x3C */
} StrafeController;

extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

static __inline__ void AddScaled(VEC3 *v, const VEC4 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

int IsShotClear__21DroneStrafeController(StrafeController *self)
{
    VEC3 target;
    VEC3 muzzle;
    Moby *moby;
    GridLink *link;
    int clear;

    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &target);
    moby = self->machine->moby;
    link = &moby->state->link;
    link->flags |= 8;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &moby->matrix, &self->config->muzzle);
    if (!MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, &target, 0)) {
        link->flags &= ~8;
        return 0;
    }
    AddScaled(&muzzle, &moby->matrix.right, self->config->muzzle.x * -2.0f);
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, &target, 0);
    link->flags &= ~8;
    return clear;
}
