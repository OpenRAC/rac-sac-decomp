/* GemGuard_StartTalk__FP4MobyT0 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a talk with another guard: remembers the partner and the current up
 * vector, blends to the first animation and makes the partner talk back.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

typedef struct GemGuardState {
    char pad_00[0x34];
    VEC4 up;                        /* 0x34 */
    char pad_44[0x78];
    unsigned char mode;             /* 0xBC */
    char pad_BD[7];
    struct Moby *partner;           /* 0xC4 */
    VEC4 talkUp;                    /* 0xC8 */
} GemGuardState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GemGuardState *state;           /* 0x58 */
} Moby;

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int a, int b, float start);
extern void CasinoGuard_StartTalk__FP4MobyT0(Moby *self, Moby *partner);

void GemGuard_StartTalk__FP4MobyT0(Moby *self, Moby *partner)
{
    GemGuardState *state = self->state;

    state->partner = partner;
    CopyVec4(&state->up, &self->up);
    CopyVec4(&state->talkUp, &self->up);
    state->mode = 2;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    CasinoGuard_StartTalk__FP4MobyT0(partner, self);
}
