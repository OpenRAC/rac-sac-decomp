/* ZillaBot_GetCurMegaBeamEndPoint__FP4MobyP4VEC3 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point the mega beam reaches now: its depth ahead of the robot, at the
 * height of the current stage.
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

typedef struct ZillaBotState {
    char pad_000[0x15C];
    float beamDepth;                /* 0x15C */
    char pad_160[0x3C];
    unsigned char stage;            /* 0x19C */
} ZillaBotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    ZillaBotState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern const float D_L05_00238E38[];

void ZillaBot_GetCurMegaBeamEndPoint__FP4MobyP4VEC3(Moby *self, VEC3 *out)
{
    ZillaBotState *state = self->state;
    float depth = state->beamDepth;

    out->x = self->matrix.pos.x + self->matrix.forward.x * depth;
    out->z = self->matrix.pos.z + self->matrix.forward.z * depth;
    out->y = D_L05_00238E38[state->stage];
}
