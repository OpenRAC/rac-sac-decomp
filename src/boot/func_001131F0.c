/* func_001131F0 -- 436 bytes.
 *
 * A function of the boot executable at 0x001131F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Evaluates a cubic Hermite curve at its middle, parameter one half: from the
 * two end points and their tangents it writes the position and the tangent
 * there.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

void func_001131F0(Vec4 *position, Vec4 *tangent, const Vec4 *p0, const Vec4 *m0, const Vec4 *p1, const Vec4 *m1)
{
    position->x = p0->x * 0.5f + m0->x * 0.125f + p1->x * 0.5f + m1->x * -0.125f;
    position->y = p0->y * 0.5f + m0->y * 0.125f + p1->y * 0.5f + m1->y * -0.125f;
    position->z = p0->z * 0.5f + m0->z * 0.125f + p1->z * 0.5f + m1->z * -0.125f;
    position->w = p0->w * 0.5f + m0->w * 0.125f + p1->w * 0.5f + m1->w * -0.125f;
    tangent->x = p0->x * -1.5f + m0->x * -0.25f + p1->x * 1.5f + m1->x * -0.25f;
    tangent->y = p0->y * -1.5f + m0->y * -0.25f + p1->y * 1.5f + m1->y * -0.25f;
    tangent->z = p0->z * -1.5f + m0->z * -0.25f + p1->z * 1.5f + m1->z * -0.25f;
    tangent->w = p0->w * -1.5f + m0->w * -0.25f + p1->w * 1.5f + m1->w * -0.25f;
}
