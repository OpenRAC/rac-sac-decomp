/* MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the moby into an animation that starts at a random time.
 */

typedef struct Moby Moby;

extern int rand(void);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *self, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *self, unsigned int anim, float blend, int loop, int force, float start);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *self, unsigned int anim, float blend, int loop, int force, float start)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, blend, loop, force, RandomRange(0.0f, MOBY_GetMobyAnimDuration__FPC4MobyUi(self, anim)));
}
