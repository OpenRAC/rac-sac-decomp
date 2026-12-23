/* Lvl07GearEventMidge_Update__FP4Mobyf -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the midge between its two idle animations at random intervals and
 * marks it for removal once its death animation has ended.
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
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

static __inline__ float RandomFloat(float lo, float hi)
{
    float r = (float)rand() * 4.656612873077392578125e-10f;
    return lo + r * (hi - lo);
}

void Lvl07GearEventMidge_Update__FP4Mobyf(Moby *self, float dt)
{
    if (!self->state->dying) {
        self->timer -= dt;
        if (self->timer < 0.0f) {
            self->timer = RandomFloat(1.0f, 3.0f);
            if (rand() & 1) {
                MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            }
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        self->flags |= 0x10;
    }
}
