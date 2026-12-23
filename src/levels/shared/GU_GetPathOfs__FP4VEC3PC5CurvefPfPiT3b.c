/* GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b -- 1016 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a cursor (position, segment, offset in the segment) along a polyline
 * to the given distance and writes the point at that distance. Without
 * looping, a distance at or past the end gives the last point and returns 3,
 * and a distance at or below zero gives the first point and returns 4; with
 * looping the distance wraps by the total length. It returns 2 when the
 * cursor was already there, 1 when it moved back and 0 when it moved forward.
 * The retail code tests the greater case although the equal and the smaller
 * one are already excluded.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_015598.c.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[4];
    Vec4 *points;
    float *lengths;
    char pad0C[4];
    float total;
    unsigned short count;
} Path;

extern float sqrtf(float x);

static __inline__ void Copy3(Vec3 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(Vec3 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add3(Vec3 *d, Vec4 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void PointOnSegment(Vec3 *out, Vec4 *points, int segment, float offset)
{
    Vec3 d;

    Sub3(&d, &points[segment + 1], &points[segment]);
    SetLength(&d, offset);
    Add3(out, &points[segment], &d);
}

int GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b(Vec3 *out, float distance, Path *path, float *position, int *segment, float *offset, int loop)
{
    Vec4 *points = path->points;
    int result = 0;
    int i;

    if (path->total <= distance) {
        if (!loop) {
            *position = path->total;
            *segment = path->count - 1;
            *offset = 0.0f;
            Copy3(out, &points[*segment]);
            return 3;
        }
        *segment = 0;
        *offset = 0.0f;
        *position = 0.0f;
        distance -= path->total;
    }
    if (distance <= 0.0f) {
        if (!loop) {
            *position = 0.0f;
            *segment = 0;
            *offset = 0.0f;
            Copy3(out, points);
            return 4;
        }
        *segment = path->count - 1;
        *offset = path->lengths[*segment];
        *position = path->total;
        distance += path->total;
    }
    i = *segment;
    if (*position == distance) {
        PointOnSegment(out, points, i, *offset);
        return 2;
    }
    if (*position < distance) {
        while (*position + path->lengths[i] < distance) {
            *position += path->lengths[i];
            i++;
        }
    } else if (*position > distance) {
        while (*position - path->lengths[i - 1] > distance) {
            *position -= path->lengths[i - 1];
            i--;
        }
        result = 1;
    }
    *segment = i;
    *offset = distance - *position;
    PointOnSegment(out, points, i, *offset);
    return result;
}
