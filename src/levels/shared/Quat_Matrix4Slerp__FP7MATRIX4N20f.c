/* Quat_Matrix4Slerp__FP7MATRIX4N20f -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends two matrix orientations by slerp when the factor is below one, otherwise copies
 * the second one; the position of the first matrix is kept.
 *
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1232B8.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

typedef struct {
    float m[12];
} MATRIX4_ROT;

typedef struct {
    MATRIX4_ROT r;
    float p[3];
} MATRIX4;

extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(QUAT *q, const MATRIX4 *m);
extern void Quat_Slerp__FP4QUATPC4QUATT1f(QUAT *out, const QUAT *a, const QUAT *b, float t);
extern void Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *m, const QUAT *q);

static __inline__ void vcopy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void quatIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

void Quat_Matrix4Slerp__FP7MATRIX4N20f(MATRIX4 *dst, MATRIX4 *src, MATRIX4 *other, float t)
{
    float pos[3];
    QUAT qa;
    QUAT qb;
    QUAT qc;

    vcopy(pos, src->p);
    if (t < 1.0f) {
        quatIdentity(&qa);
        quatIdentity(&qb);
        quatIdentity(&qc);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(&qa, src);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(&qb, other);
        Quat_Slerp__FP4QUATPC4QUATT1f(&qc, &qa, &qb, t);
        Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(dst, &qc);
    } else {
        dst->r = other->r;
    }
    vcopy(dst->p, pos);
}
