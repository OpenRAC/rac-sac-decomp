/* Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position along a surface normal until it is one radius in front of the
 * contact point, or two radii when it was behind the surface.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

void Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(VEC3 *pos, const VEC3 *contact, const VEC3 *normal, float radius)
{
    VEC3 delta;
    float side;

    Vec3Sub(&delta, pos, contact);
    side = Vec3Dot(normal, &delta);
    if (side >= 0.0f)
        Vec3AddScaled(pos, normal, radius - side);
    else
        Vec3AddScaled(pos, normal, 2.0f * radius - side);
}
