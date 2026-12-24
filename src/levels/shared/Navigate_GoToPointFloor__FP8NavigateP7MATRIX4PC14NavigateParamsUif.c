/* Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the speed and moves along the floor in the facing direction, or backwards
 * with flag 0x80.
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

extern void Navigate_CalcSpeed__FP8NavigatePC4VEC3PC14NavigateParamsUi(Navigate *self, const VEC3 *pos, const NavigateParams *params, unsigned int flags);
extern int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUif(Navigate *self, MATRIX4 *matrix, const VEC3 *move, const NavigateParams *params, unsigned int flags, float amount);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(Navigate *self, MATRIX4 *matrix, const NavigateParams *params, unsigned int flags, float amount)
{
    VEC3 move;

    Navigate_CalcSpeed__FP8NavigatePC4VEC3PC14NavigateParamsUi(self, (const VEC3 *)&matrix->pos, params, flags);
    if (flags & 0x80) {
        Negate(&move, (const VEC3 *)&matrix->forward);
    } else {
        Copy3(&move, (const VEC3 *)&matrix->forward);
    }
    Scale(&move, &move, self->speed);
    return Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUif(self, matrix, &move, params, flags, amount);
}
