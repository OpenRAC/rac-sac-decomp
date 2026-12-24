/* Lvl04ChaseGondola_GetRandOffsetOnGondola__FP4MobyP4VEC3 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point of the gondola's floor, in its own space.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int rand(void);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * 4.65661287e-10f * range + min;
}

void Lvl04ChaseGondola_GetRandOffsetOnGondola__FP4MobyP4VEC3(struct Moby *self, VEC3 *offset)
{
    offset->x = RandRange(-2.492f, 2.492f);
    offset->y = 0.0f;
    offset->z = RandRange(-6.131f, 6.131f);
}
