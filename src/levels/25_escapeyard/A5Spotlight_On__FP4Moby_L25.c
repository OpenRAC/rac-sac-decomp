/* A5Spotlight_On__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the spotlight on: unless it already has a light, builds a frame along
 * the up axis of the moby at its position and creates the light there.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct SpotlightParams {
    char pad_00[4];
} SpotlightParams;

typedef struct A5SpotlightState {
    int light;                      /* 0x00 */
    MATRIX43 frame;                 /* 0x04 */
    char pad_34[0x2C];
    SpotlightParams params;         /* 0x60 */
} A5SpotlightState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    A5SpotlightState *state;        /* 0x58 */
} Moby;

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const MATRIX43 *frame, const SpotlightParams *params);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX43 *out, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->row[0], &out->row[1], forward);
    Copy(&out->row[2], forward);
}

void A5Spotlight_On__FP4Moby(Moby *moby)
{
    A5SpotlightState *state = moby->state;

    if (state->light == 0) {
        MakeLookAt(&state->frame, &moby->up);
        Copy(&state->frame.row[3], &moby->pos);
        state->light = Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(&state->frame, &state->params);
        moby->mode = 1;
    }
}
