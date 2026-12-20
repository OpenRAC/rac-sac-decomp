/* GCSUTIL_EvalCurveInternal__H1Z5DVEC3_PX01P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator_v -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Interpolates between two curve keyframes, producing a quantised position, a vector and a normalised quaternion.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_130330.c.
 */
extern float sqrtf(float x);

typedef struct KF {
    float p[3];
    float q[3];
    float v[3];
    unsigned char pad24[0xC];
    float w;
    unsigned char pad34[4];
} KF;

typedef struct Interp {
    int idx;            /* 0x00 */
    float t;            /* 0x04 */
    unsigned char pad08[0xC];   /* 0x08-0x13 */
} Interp;

extern long long fptodp(float x);

void GCSUTIL_EvalCurveInternal__H1Z5DVEC3_PX01P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator_v(long long *pos, float *quat, float *vec, KF **keys, Interp *it)
{
    int idx;
    KF *base;
    KF *a;
    KF *b;
    float t;
    float *pv0;
    float *pv1;
    float *pq0;
    float *pq1;
    float s;
    float l2;
    float inv;

    idx = it->idx;
    if (idx <= 0) {
        idx = 0;
    }
    base = *keys;
    a = &base[idx];
    b = &base[idx + 1];
    t = it->t * a->w;
    s = 1.0f - t;
    pos[0] = fptodp(a->p[0] * s + b->p[0] * t);
    pos[1] = fptodp(a->p[1] * s + b->p[1] * t);
    pos[2] = fptodp(a->p[2] * s + b->p[2] * t);
    pv0 = a->v;
    pv1 = b->v;
    vec[0] = pv0[0] * s + pv1[0] * t;
    vec[1] = pv0[1] * s + pv1[1] * t;
    vec[2] = pv0[2] * s + pv1[2] * t;
    pq0 = a->q;
    pq1 = b->q;
    quat[0] = pq0[0] * s + pq1[0] * t;
    quat[1] = pq0[1] * s + pq1[1] * t;
    quat[2] = pq0[2] * s + pq1[2] * t;
    l2 = quat[0] * quat[0] + quat[1] * quat[1] + quat[2] * quat[2];
    if (l2 < 9.536743e-7f) {
        quat[0] = pq0[0];
        quat[1] = pq0[1];
        quat[2] = pq0[2];
    } else {
        inv = 1.0f / sqrtf(l2);
        quat[0] = inv * quat[0];
        quat[1] = inv * quat[1];
        quat[2] = inv * quat[2];
    }
}
