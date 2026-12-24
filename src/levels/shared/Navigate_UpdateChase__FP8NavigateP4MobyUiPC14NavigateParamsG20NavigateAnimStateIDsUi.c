/* Navigate_UpdateChase__FP8NavigateP4MobyUiPC14NavigateParamsG20NavigateAnimStateIDsUi -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a chaser towards its goal. On arrival it turns to the target unless flag 8 is
 * set; returns 1 when it was blocked and hardly moved.
 * The target query gets its two points in the swapped order, as in the original, so the
 * result is written over the position of the moby.
 * The retail code copies the animation ids once more before it passes them on.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct SpringParams {
    float acceleration; /* 0x0 */
    float deceleration; /* 0x4 */
    float maxSpeed; /* 0x8 */
} SpringParams;

typedef struct NavigateParams {
    SpringParams move; /* 0x00 */
    SpringParams turn; /* 0x0C */
    float speed; /* 0x18 */
} NavigateParams;

typedef struct Navigate {
    VEC2 target; /* 0x00 */
    float turnOffset; /* 0x08 */
    float turnSpeed; /* 0x0C */
    struct Trigger *trigger; /* 0x10 */
    struct Curve *curve; /* 0x14 */
    struct Moby *avoid; /* 0x18 */
    float speed; /* 0x1C */
    float acceleration; /* 0x20 */
    char pad_24[0x4];
    const struct NavigateVTable *vtable; /* 0x28 */
    void *userData; /* 0x2C */
    unsigned char unk_30; /* 0x30 */
    unsigned char mode; /* 0x31 */
} Navigate;

typedef struct NavigateAnimStateIDs {
    unsigned char id[4];
} NavigateAnimStateIDs;

extern int Navigate_GoToPointAnim__FP8NavigateP4MobyPC14NavigateParamsG20NavigateAnimStateIDsUi(Navigate *self, Moby *moby, const NavigateParams *params, NavigateAnimStateIDs anims, unsigned int flags);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC3(unsigned int target, const VEC3 *pos, VEC3 *direction);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *offset, float *speed, const VEC3 *direction, const SpringParams *params);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float LengthSquared(float x, float z)
{
    return x * x + z * z;
}

static __inline__ int GoToPointAnim(Navigate *self, Moby *moby, const NavigateParams *params, NavigateAnimStateIDs anims, unsigned int flags)
{
    return Navigate_GoToPointAnim__FP8NavigateP4MobyPC14NavigateParamsG20NavigateAnimStateIDsUi(self, moby, params, anims, flags);
}

int Navigate_UpdateChase__FP8NavigateP4MobyUiPC14NavigateParamsG20NavigateAnimStateIDsUi(Navigate *self, Moby *moby, unsigned int target, const NavigateParams *params, NavigateAnimStateIDs anims, unsigned int flags)
{
    VEC4 oldPos;
    int result;

    Copy4(&oldPos, &moby->matrix.pos);
    result = GoToPointAnim(self, moby, params, anims, flags);
    if (result == 0) {
        if (!(flags & 8)) {
            VEC3 direction;

            ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC3(target, &direction, (VEC3 *)&moby->matrix.pos);
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
                &moby->matrix, &self->turnOffset, &self->turnSpeed, &direction, &params->turn);
        }
    } else if (result == 2) {
        if (LengthSquared(oldPos.x - moby->matrix.pos.x, oldPos.z - moby->matrix.pos.z) <= 0.09f) {
            return 1;
        }
    }
    return 0;
}
