/* COL_FindFirstIntersectingTriZ__FR4VEC3fPfPbf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards its arguments to the orthogonal triangle intersection search
 * with the first axis selector fixed to 2, the second to 0 and the third to 1.
 */

struct VEC3;

extern int COL_FindFirstIntersectingTriOrthog__FUcUcUcR4VEC3fPfPbf(
    unsigned char axis0, unsigned char axis1, unsigned char axis2,
    struct VEC3 *vec, float value, float *out, unsigned char *found, float radius);

int COL_FindFirstIntersectingTriZ__FR4VEC3fPfPbf(struct VEC3 *vec, float value, float *out,
                                                 unsigned char *found, float radius)
{
    return COL_FindFirstIntersectingTriOrthog__FUcUcUcR4VEC3fPfPbf(2, 0, 1, vec, value, out, found, radius);
}
