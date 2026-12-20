/* GetRandomIdleTimer__9NinjaSpar -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a float scaled down from a C library rand() value.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1DC8A8.c.
 */

int rand(void);

static __inline__ float RandRange(float lo, float hi)
{
    return lo + (float)rand() * 4.656612873077392578125e-10f * (hi - lo);
}

float GetRandomIdleTimer__9NinjaSpar(void *self)
{
    return RandRange(0.0f, 1.0f);
}
