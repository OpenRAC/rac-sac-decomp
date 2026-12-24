/* Navigate_SetTargetPosInt__FP8NavigatePC4VEC3b -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the target of the navigator, first moved to a valid position when asked.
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

extern int Navigate_MakeValidPosInt__FPC8NavigateP4VEC4PbUi(const Navigate *self, VEC4 *pos, unsigned char *moved, unsigned int flags);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

int Navigate_SetTargetPosInt__FP8NavigatePC4VEC3b(Navigate *self, const VEC3 *pos, int makeValid)
{
    if (makeValid) {
        VEC4 valid;

        SetPoint(&valid, pos);
        Navigate_MakeValidPosInt__FPC8NavigateP4VEC4PbUi(self, &valid, 0, 1);
        self->target.x = valid.x;
        self->target.z = valid.z;
    } else {
        self->target.x = pos->x;
        self->target.z = pos->z;
    }
    return 1;
}
