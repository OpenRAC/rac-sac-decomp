/* MOBY_SnapMobyAnimRandStart__FP4MobyUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps an object to an animation at a random point of its duration.
 * The lower limit is zero; the retail code still subtracts and adds it.
 */

typedef struct Moby Moby;

extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

/* Random number between two limits. */
static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return range * (rand() * (1.0f / 2147483648.0f)) + min;
}

void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim)
{
    MOBY_SnapMobyAnim__FP4MobyUif(moby, anim, RandomRange(0.0f, MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, anim)));
}
