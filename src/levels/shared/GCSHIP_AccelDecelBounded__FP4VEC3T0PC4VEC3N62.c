/* GCSHIP_AccelDecelBounded__FP4VEC3T0PC4VEC3N62 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the bounded acceleration and deceleration step to each of the three
 * components of a vector.
 */

typedef struct VEC3 { float v[3]; } VEC3;

extern void GCSHIP_AccelDecelBounded__FPfT0fffffff(float *position, float *velocity, float target, float accel,
                                                   float decel, float minSpeed, float maxSpeed, float minimum,
                                                   float maximum);

void GCSHIP_AccelDecelBounded__FP4VEC3T0PC4VEC3N62(VEC3 *position, VEC3 *velocity, const VEC3 *target,
                                                   const VEC3 *accel, const VEC3 *decel, const VEC3 *minSpeed,
                                                   const VEC3 *maxSpeed, const VEC3 *minimum, const VEC3 *maximum)
{
    int i;

    for (i = 0; i < 3; i++)
        GCSHIP_AccelDecelBounded__FPfT0fffffff(&position->v[i], &velocity->v[i], target->v[i], accel->v[i],
                                               decel->v[i], minSpeed->v[i], maxSpeed->v[i], minimum->v[i],
                                               maximum->v[i]);
}
