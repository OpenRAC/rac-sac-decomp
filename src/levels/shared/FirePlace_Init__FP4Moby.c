/* FirePlace_Init__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the three flames of a fireplace to double size and gives each a random
 * start phase and the matching end phase.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;               /* 0x30 */
    void *type;             /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
} Moby;

typedef struct {
    float size[3];          /* 0x00 */
    float start[3];         /* 0x0C */
    float end[3];           /* 0x18 */
} FirePlaceState;

extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    return rand() * ((max - min) * (1.0f / 2147483648.0f)) + min;
}

int FirePlace_Init__FP4Moby(Moby *self)
{
    FirePlaceState *state = self->state;

    state->size[0] = 2.0f;
    state->size[1] = 2.0f;
    state->size[2] = 2.0f;
    state->start[0] = RandomRange(0.0f, 1.0f);
    state->end[0] = state->start[0] + 1.0f;
    state->start[1] = RandomRange(0.0f, 1.0f);
    state->end[1] = state->start[1] + 1.0f;
    state->start[2] = RandomRange(0.0f, 1.0f);
    state->end[2] = state->start[2] + 1.0f;
    return 1;
}
