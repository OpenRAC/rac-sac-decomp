/* TangleVineTrap_TargetDied__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the trap let go of its dead victim: starts the animation at a slightly
 * random speed, unless the trap is already squeezing, bursting or letting go.
 */

typedef struct Sub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} Sub;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2];
    Sub *sub;                       /* 0x48 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b,
                                               float start);
extern int rand(void);

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.65661287e-10f * range + low;
}

void TangleVineTrap_TargetDied__FP4Moby(Moby *self)
{
    if (self->mode != 4 && self->mode != 1 && self->mode != 5) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
        self->sub->speed = RandomRange(0.8f, 1.2f - 0.8f);
        self->mode = 5;
    }
}
