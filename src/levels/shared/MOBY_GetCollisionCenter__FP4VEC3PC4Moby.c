/* MOBY_GetCollisionCenter__FP4VEC3PC4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the midpoint of the two points the collision box of the moby
 * returns, when the query succeeds.
 * Returns whether it succeeded.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0824E8.c.
 */
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(float *first, float *second, void *source);

int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(float *out, void *source)
{
    float first[4];
    float second[4];
    int found;

    found = MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(first, second, source) != 0;
    if (found) {
        out[0] = (first[0] + second[0]) * 0.5f;
        out[1] = (first[1] + second[1]) * 0.5f;
        out[2] = (first[2] + second[2]) * 0.5f;
    }
    return found;
}
