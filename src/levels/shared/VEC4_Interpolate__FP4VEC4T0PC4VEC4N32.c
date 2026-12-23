/* VEC4_Interpolate__FP4VEC4T0PC4VEC4N32 -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates a cubic Hermite curve at its middle, from its start point and tangent
 * (a, b) and its end point and tangent (c, d): the first result is the point there,
 * the second one the tangent.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

void VEC4_Interpolate__FP4VEC4T0PC4VEC4N32(VEC4 *point, VEC4 *tangent, const VEC4 *a, const VEC4 *b, const VEC4 *c, const VEC4 *d)
{
    point->x = a->x * 0.5f + b->x * 0.125f + c->x * 0.5f + d->x * -0.125f;
    point->y = a->y * 0.5f + b->y * 0.125f + c->y * 0.5f + d->y * -0.125f;
    point->z = a->z * 0.5f + b->z * 0.125f + c->z * 0.5f + d->z * -0.125f;
    point->w = a->w * 0.5f + b->w * 0.125f + c->w * 0.5f + d->w * -0.125f;
    tangent->x = a->x * -1.5f + b->x * -0.25f + c->x * 1.5f + d->x * -0.25f;
    tangent->y = a->y * -1.5f + b->y * -0.25f + c->y * 1.5f + d->y * -0.25f;
    tangent->z = a->z * -1.5f + b->z * -0.25f + c->z * 1.5f + d->z * -0.25f;
    tangent->w = a->w * -1.5f + b->w * -0.25f + c->w * 1.5f + d->w * -0.25f;
}
