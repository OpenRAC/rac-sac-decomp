/* GCSUTIL_EvalCurveInternal__H1Z4VEC3_PX01P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator_v
 * -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a frame index, clamped at zero, and a time offset, and blends that
 * frame with the next one. The factor is the offset times the rate stored in
 * the first frame. It writes a blended position, a blended direction scaled
 * to unit length and a third blended vector. When the blended direction is
 * almost zero the direction of the first frame is copied instead.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_130148.c.
 */

extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 p;
    Vec3 q;
    Vec3 r;
    char pad_24[0xC];
    float rate;
    char pad_34[4];
} Frame;

typedef struct {
    int index;
    float t;
} Cursor;

typedef struct {
    Frame *frames;
} Track;

static __inline__ void Lerp(Vec3 *o, const Vec3 *a, const Vec3 *b, float f, float g)
{
    o->x = a->x * g + b->x * f;
    o->y = a->y * g + b->y * f;
    o->z = a->z * g + b->z * f;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Normalize3Or(Vec3 *v, const Vec3 *fallback)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        Copy3(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

void GCSUTIL_EvalCurveInternal__H1Z4VEC3_PX01P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator_v(Vec3 *p, Vec3 *q, Vec3 *r, Track *track, Cursor *cur)
{
    Frame *a;
    Frame *b;
    int i;
    float f;
    float g;

    i = cur->index;
    if (i <= 0) {
        i = 0;
    }
    a = &track->frames[i];
    b = &track->frames[i + 1];
    f = cur->t * a->rate;
    g = 1.0f - f;
    Lerp(p, &a->p, &b->p, f, g);
    Lerp(r, &a->r, &b->r, f, g);
    Lerp(q, &a->q, &b->q, f, g);
    Normalize3Or(q, &a->q);
}
