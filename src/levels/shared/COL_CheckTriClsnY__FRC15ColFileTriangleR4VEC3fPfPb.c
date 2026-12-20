/* COL_CheckTriClsnY__FRC15ColFileTriangleR4VEC3fPfPb -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the orthogonal triangle collision check for the Y axis.
 */

struct ColFileTriangle;
struct VEC3;

extern int COL_CheckTriClsnOrthog__FUcUcUcRC15ColFileTriangleR4VEC3fPfPb(unsigned char a,
    unsigned char b, unsigned char c, const struct ColFileTriangle *tri,
    struct VEC3 *vec, float value, float *out, unsigned char *flag);

int COL_CheckTriClsnY__FRC15ColFileTriangleR4VEC3fPfPb(const struct ColFileTriangle *tri,
    struct VEC3 *vec, float value, float *out, unsigned char *flag)
{
    return COL_CheckTriClsnOrthog__FUcUcUcRC15ColFileTriangleR4VEC3fPfPb(1, 0, 2, tri, vec, value, out, flag);
}
