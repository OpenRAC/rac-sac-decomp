/* Start__14QwarkLaserEyesP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the three beams of the laser eyes at the moby and hooks the effect to
 * the animation of the player.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EyeState {
    char pad_000[0x138];
    VEC3 beamStart;                         /* 0x138 */
    VEC3 beamEnd;                           /* 0x144 */
} EyeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    EyeState *state;                        /* 0x58 */
} Moby;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct Line_Group {
    char unk_00[0x60];
} Line_Group;

typedef struct QwarkLaserEyes {
    int unk_00[2];                          /* 0x00 */
    const VMethod *vtbl;                    /* 0x08 */
    Moby *moby;                             /* 0x0C */
    Line_Group lines[3];                    /* 0x10 */
    float length;                           /* 0x130 */
} QwarkLaserEyes;

typedef struct Line_Params {
    int unk_00[5];
} Line_Params;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int D_L18_00214258[3];
extern Line_Params D_L18_0024CCB0[3];

extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *lines, int type, const VEC3 *start, const VEC3 *end, const Line_Params *params);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Start__14QwarkLaserEyesP4Moby(QwarkLaserEyes *self, Moby *moby)
{
    EyeState *state;
    unsigned int i;

    self->moby = moby;
    state = moby->state;
    CopyVec3(&state->beamStart, &moby->pos);
    CopyVec3(&state->beamEnd, &state->beamStart);
    state->beamEnd.y += 0.1f;
    for (i = 0; i < 3; i++) {
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&self->lines[i], D_L18_00214258[i], &state->beamStart, &state->beamEnd, &D_L18_0024CCB0[i]);
    }
    self->vtbl[3].func((char *)self + self->vtbl[3].delta, g_pActivePlayer->moby);
    self->length = 0.01f;
}
