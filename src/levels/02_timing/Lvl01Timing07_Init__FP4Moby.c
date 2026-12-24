/* Lvl01Timing07_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the four links of the seventh timing section and resets its state.
 */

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

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct Timing07State {
    VEC2 unk_00; /* 0x00 */
    float startX; /* 0x08 */
    int unk_0C; /* 0x0C */
    int unk_10; /* 0x10 */
} Timing07State;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    MobyLink *links; /* 0x54 */
    Timing07State *state; /* 0x58 */
} Moby;

extern const VEC3 g_zeroVec3;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

static __inline__ void SetGround(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

int Lvl01Timing07_Init__FP4Moby(Moby *self)
{
    MobyLink *links = self->links;
    Timing07State *state = self->state;

    MOBY_InitMobyLink__FP8MobyLinkb(&links[0], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&links[1], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&links[2], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&links[3], 0);
    SetGround(&state->unk_00, &g_zeroVec3);
    state->startX = self->matrix.pos.x;
    state->unk_10 = 0;
    return 1;
}
