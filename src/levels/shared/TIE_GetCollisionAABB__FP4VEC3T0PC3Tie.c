/* TIE_GetCollisionAABB__FP4VEC3T0PC3Tie -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the centre and half-extent of a tie collision box, runs the
 * oriented-box-to-AABB helper on the two points, then moves both points
 * by the tie's translation.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_083A50.c.
 */

struct TIE_CollQ {
    char pad_00[0x38];
    float lo_38[3];     /* 0x38 */
    float hi_44[3];     /* 0x44 */
};

struct TIE_CollP {
    char pad_00[8];
    struct TIE_CollQ *q_08;
};

struct TIE_CollW {
    float m[12];                /* 0x00 rotation rows */
    float t_30[3];              /* 0x30 translation */
    char pad_3C[4];
    struct TIE_CollP *p_40;     /* 0x40 */
};

extern void GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(float *a, float *b, float *c, float *h,
    float *r0, float *r1, float *r2);

static __inline__ void TIE_CollMid(float *d, float *a, float *b)
{
    float x;
    float y;
    float z;

    x = (a[0] + b[0]) * 0.5f;
    y = (a[1] + b[1]) * 0.5f;
    z = (a[2] + b[2]) * 0.5f;
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

static __inline__ void TIE_CollSub(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void TIE_CollAdd(float *d, float *t)
{
    d[0] += t[0];
    d[1] += t[1];
    d[2] += t[2];
}

int TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(float *a, float *b, struct TIE_CollW *w)
{
    struct TIE_CollQ *q;
    float c[3];
    float h[3];

    if (w->p_40 == 0) {
        return 0;
    }
    q = w->p_40->q_08;
    if (q == 0) {
        return 0;
    }
    TIE_CollMid(c, q->lo_38, q->hi_44);
    TIE_CollSub(h, c, q->lo_38);
    GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(a, b, c, h, w->m, w->m + 4, w->m + 8);
    TIE_CollAdd(a, w->t_30);
    TIE_CollAdd(b, w->t_30);
    return 1;
}
