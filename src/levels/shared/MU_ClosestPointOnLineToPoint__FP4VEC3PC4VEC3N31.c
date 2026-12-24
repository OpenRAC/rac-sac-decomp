/* MU_ClosestPointOnLineToPoint__FP4VEC3PC4VEC3N31 -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of a segment closest to a given point and returns its
 * position along the segment, from 0 to 1; the caller supplies end - start.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float k)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a)
{
    out->x = out->x + a->x;
    out->y = out->y + a->y;
    out->z = out->z + a->z;
}

float MU_ClosestPointOnLineToPoint__FP4VEC3PC4VEC3N31(
    VEC3 *out, const VEC3 *start, const VEC3 *end, const VEC3 *line, const VEC3 *point)
{
    VEC3 toPoint;
    float dot;
    float lengthSq;
    float length;
    float inv;
    float along;
    float t;

    Sub(&toPoint, point, start);
    dot = Dot(line, &toPoint);
    if (dot < 0.0f || fabsf(lengthSq = Dot(line, line)) < 0.001f) {
        Copy(out, start);
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    along = dot * inv;
    if (along > length) {
        Copy(out, end);
        return 1.0f;
    }
    t = along * inv;
    Scale(out, line, t);
    Add(out, start);
    return t;
}
