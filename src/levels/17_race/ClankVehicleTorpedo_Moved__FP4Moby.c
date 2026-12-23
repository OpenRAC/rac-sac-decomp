/* ClankVehicleTorpedo_Moved__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shifts the torpedo's trail by the distance the torpedo was moved.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct ClankVehicleTorpedoState {
    char pad_00[0x10];
    char trail[0x24];               /* 0x10 */
    VEC3 lastPos;                   /* 0x34 */
} ClankVehicleTorpedoState;

extern void RIBBON_Translate__FP25RIBBON_LinearVOffsetGroupPC4VEC3(void *group, const VEC3 *offset);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void ClankVehicleTorpedo_Moved__FP4Moby(Moby *self)
{
    ClankVehicleTorpedoState *state = self->state;
    VEC3 offset;

    Subtract(&offset, &self->pos, &state->lastPos);
    RIBBON_Translate__FP25RIBBON_LinearVOffsetGroupPC4VEC3(state->trail, &offset);
}
