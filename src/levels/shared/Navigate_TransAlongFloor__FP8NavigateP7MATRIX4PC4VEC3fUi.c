/* Navigate_TransAlongFloor__FP8NavigateP7MATRIX4PC4VEC3fUi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a matrix along the floor by a scaled direction, kept inside the trigger
 * unless the flags say otherwise, then corrects the position.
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

extern int GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(VEC4 *pos, const VEC3 *move, struct Trigger *trigger, float *height, float radius);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *self, VEC4 *pos, unsigned char *moved, unsigned int flags);

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ unsigned char UsesTrigger(unsigned int flags)
{
    return (flags & 1) == 0;
}

int Navigate_TransAlongFloor__FP8NavigateP7MATRIX4PC4VEC3fUi(Navigate *self, MATRIX4 *matrix, const VEC3 *direction, float distance, unsigned int flags)
{
    VEC3 move;
    int result;

    Scale(&move, direction, distance);
    result = GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&matrix->pos, &move, UsesTrigger(flags) ? self->trigger : 0, 0, 0.25f);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self, &matrix->pos, 0, 5);
    return result;
}
