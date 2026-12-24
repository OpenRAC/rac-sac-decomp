/* IntersectSweptSphereWithCapsule__FPfP4VEC3T1PC4VEC3T3ffT3T3f -- 1624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a sphere along a line against a capsule. The capsule is brought into the space
 * of the line, scaled so that the two radii add up to one, then both end spheres and the
 * cylinder are tested; returns the distance, the contact point and the normal.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

extern const VEC3 G_AtVector;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void GetWorldToLineMatrix__FP7MATRIX4PC4VEC3T1(MATRIX4 *out, const VEC3 *origin, const VEC3 *direction);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ VEC3 *Row(VEC4 *rows, int i)
{
    return (VEC3 *)&rows[i];
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Blend(VEC3 *out, const VEC3 *a, const VEC3 *b, float weightA, float weightB)
{
    out->x = a->x * weightA + b->x * weightB;
    out->y = a->y * weightA + b->y * weightB;
    out->z = a->z * weightA + b->z * weightB;
}

static __inline__ void Normalize(VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float length = sqrtf(lengthSquared);
        float scale =
            1.0f / length;

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

int IntersectSweptSphereWithCapsule__FPfP4VEC3T1PC4VEC3T3ffT3T3f(float *out, VEC3 *hit, VEC3 *normal,
    const VEC3 *start, const VEC3 *direction, float length, float sphereRadius,
    const VEC3 *endA, const VEC3 *endB, float capsuleRadius)
{
    MATRIX4 toLine;
    VEC4 ends[2];
    float radius = sphereRadius + capsuleRadius;
    float invRadius =
        1.0f / radius;
    float ax, ay, az, bx, by, bz, dx, dy, dz;
    float reach, distance, weightA, weightB;
    float flatA, flatB;
    int i;

    GetWorldToLineMatrix__FP7MATRIX4PC4VEC3T1(&toLine, start, direction);
    for (i = 0; i < 4; i++) {
        Scale((VEC3 *)&toLine.row[i], (VEC3 *)&toLine.row[i], invRadius);
    }
    reach = length * invRadius;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Row(ends, 0), &toLine, endA);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Row(ends, 1), &toLine, endB);
    ax = Row(ends, 0)->x;
    ay = Row(ends, 0)->y;
    az = Row(ends, 0)->z;
    bx = Row(ends, 1)->x;
    by = Row(ends, 1)->y;
    bz = Row(ends, 1)->z;
    dx = bx - ax;
    dy = by - ay;
    dz = bz - az;

    /* Bounding boxes of the capsule and of the swept line. */
    {
        float half = reach * 0.5f;
        float lowX = (ax + bx - fabsf(dx)) * 0.5f;
        float lowY = (ay + by - fabsf(dy)) * 0.5f;
        float lowZ = (az + bz - fabsf(dz)) * 0.5f;
        float highX = (ax + bx + fabsf(dx)) * 0.5f;
        float highY = (ay + by + fabsf(dy)) * 0.5f;
        float highZ = (az + bz + fabsf(dz)) * 0.5f;
        float midX = (lowX + highX) * 0.5f;
        float midY = (lowY + highY) * 0.5f;
        float midZ = (lowZ + highZ) * 0.5f;
        float sizeX = midX - lowX;
        float sizeY = midY - lowY;
        float sizeZ = midZ - lowZ;

        if (fabsf(midX) > sizeX + 1.0f)
            return 0;
        if (fabsf(midY) > sizeY + 1.0f)
            return 0;
        if (fabsf(midZ - half) > sizeZ + half + 1.0f)
            return 0;
    }

    distance = reach;
    flatA = ax * ax + ay * ay;
    flatB = bx * bx + by * by;
    /* The sphere at each end. */
    {
        float under = 1.0f - flatA;

        if (under >= 0.0f) {
            float t = az - sqrtf(under);

            if (t < distance && t >= 0.0f) {
                distance = t;
                weightA = 1.0f;
                weightB = 0.0f;
            }
        }
    }
    {
        float under = 1.0f - flatB;

        if (under >= 0.0f) {
            float t = bz - sqrtf(under);

            if (t < distance && t >= 0.0f) {
                distance = t;
                weightA = 0.0f;
                weightB = 1.0f;
            }
        }
    }
    /* The cylinder between them. */
    {
        float flat = dx * dx + dy * dy;
        float full = flat + dz * dz;
        float flatDot = dx * ax + dy * ay;
        float dot = flatDot + dz * az;
        float square = flatA + az * az;
        float middle = flat * az - dz * flatDot;
        float under = middle * middle + flat * (full - full * square + dot * dot);

        if (under >= 0.0f && flat >= 9.5367431640625e-07f) {
            float root = middle - sqrtf(under);
            float half = distance * 0.5f;
            float t =
                root / flat;
            float along = dz * t - dot;
            float weight =
                along / full;

            if (fabsf(t - half) <= half && fabsf(weight - 0.5f) <= 0.5f) {
                distance = t;
                weightB = weight;
                weightA = 1.0f - weight;
            }
        }
    }
    if (distance < reach) {
        VEC3 center;
        float travel = distance * radius;

        Blend(hit, endA, endB, weightA, weightB);
        *out = travel;
        AddScaled(&center, start, direction, travel);
        Subtract(normal, &center, hit);
        Normalize(normal, &G_AtVector);
        AddScaled(hit, hit, normal, capsuleRadius);
        return 1;
    }
    return 0;
}
