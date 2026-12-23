/* GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4 -- 1216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position along a curve by a given distance, forwards or backwards, and
 * steps the point index when the end of the segment is passed. Optionally reports
 * the direction and the progress; returns 1 while on the last point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Curve {
    int unk_00;
    VEC4 *points;            /* 0x04 */
    char pad_08[0xC];
    unsigned short count;    /* 0x14 */
} Curve;

extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SubtractPos(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void CopyPoint(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float lengthSq = LengthSq(v);
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    scale = length / sqrtf(lengthSq);
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = LengthSq(v);
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ const VEC4 *GetPoint(const Curve *curve, int index)
{
    return &curve->points[index];
}

int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve, unsigned char *index, float distance,
                                               int forward, VEC3 *direction, float *progress, int snap)
{
    const VEC4 *from;
    const VEC4 *to;
    VEC3 travelled;
    VEC3 segment;
    VEC3 step;
    float segmentSq;
    float travelledSq;

    if (forward) {
        int next = *index + 1;

        to = next < curve->count ? &curve->points[next] : &curve->points[0];
    } else {
        to = *index - 1 >= 0 ? GetPoint(curve, *index - 1) : GetPoint(curve, curve->count - 1);
    }
    from = GetPoint(curve, *index);
    Subtract(&segment, to, from);
    SubtractPos(&travelled, from, pos);
    segmentSq = LengthSq(&segment);
    travelledSq = LengthSq(&travelled);

    if (progress) {
        float t = travelledSq / segmentSq;

        *progress = *index;
        t = Sqrt(t);
        if (forward) {
            *progress += t;
        } else {
            *progress += 1.0f - t;
        }
        *progress /= curve->count - 1;
    }

    if (travelledSq >= segmentSq) {
        if (snap) {
            CopyPoint(pos, to);
        }
        if (forward) {
            (*index)++;
            if (*index >= curve->count) {
                *index = 0;
            }
        } else {
            if (*index - 1 >= 0) {
                (*index)--;
            } else {
                *index = curve->count - 1;
            }
        }
        if (forward) {
            int next = *index + 1;

            to = next < curve->count ? &curve->points[next] : &curve->points[0];
        } else {
            to = *index - 1 >= 0 ? GetPoint(curve, *index - 1) : GetPoint(curve, curve->count - 1);
        }
        from = GetPoint(curve, *index);
    }

    Subtract(&step, to, from);
    if (direction) {
        Normalize(direction, &step);
    }
    SetLength(&step, &step, distance);
    AddTo(pos, &step);

    if (forward ? *index == curve->count - 1 : *index == 0) {
        return 1;
    }
    return 0;
}
