/* ClankPack_Init__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the colour of the pack and starts its animation clock, which wraps every
 * two units.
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

typedef struct ClankPackState {
    int unk_00;                     /* 0x00 */
    float time;                     /* 0x04 */
} ClankPackState;

static __inline__ void AdvanceTime(float *time, float step)
{
    *time += step;
    if (*time >= 2.0f)
        *time -= 2.0f;
}

int ClankPack_Init__FP4Moby(Moby *self)
{
    ClankPackState *state = self->state;
    float step;

    state->time = 0.0f;
    step = state->time;
    self->color = 0xFF007000;
    AdvanceTime(&state->time, step);
    return 1;
}
