/* Lvl07GearEventMidge_Init__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the midge in its idle animation, sets its draw and update distances
 * and picks the time until its first animation change.
 */

typedef struct MidgeState {
    unsigned char dying;        /* 0x00 */
} MidgeState;

typedef struct Moby {
    char pad_00[0x58];
    MidgeState *state;          /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
    char pad_74[0x76 - 0x74];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance; /* 0x77 */
} Moby;

extern int rand(void);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ float RandomFloat(float lo, float hi)
{
    float r = (float)rand() * 4.656612873077392578125e-10f;
    return lo + r * (hi - lo);
}

int Lvl07GearEventMidge_Init__FP4Moby(Moby *self)
{
    self->state->dying = 0;
    MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    self->updateDistance = 30;
    self->drawDistance = 30;
    self->timer = RandomFloat(1.0f, 3.0f);
    return 1;
}
