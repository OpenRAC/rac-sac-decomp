/* GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData -- 428 bytes. LEVEL24.REL 0x0C3B38 (2 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: redundant aliases and copies:: float *p,*q,*r aliases, q[1..3]
 * indexing into the struct fields, s1..s6 hoisted copies of struct fields,
 * array indexing of the output. Without it: retail s0=&s->a (dir), s1=s,
 * s2=out; mine s0=s, s1=dir, s2=out (register-number swap only); 83 words
 * differ, size now 428 = retail.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FDA50.c (commit 3470a58cb).
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    char pad0[8];
    float c2;
    float c3;
    float c4;
    float c5;
} M;
typedef struct {
    M *m;
    float ax, ay, az;
    float bx, by, bz;
} S;
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(float *out0, float *out1, float *a);

void GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData(float *out, S *s)
{
    M *m;
    float *p;
    float *q;
    float *r;
    float t, u, w, n, inv, x;
    float s1, s2, s3, s4, s5, s6;

    m = s->m;
    q = &m->c2;
    s1 = s->ax;
    s4 = s->bx;
    t = m->c2 * s1 + q[1] * s4;
    s->bx = q[2] * s1 + q[3] * s4;
    s5 = s->by;
    s2 = s->ay;
    s3 = s->az - 1.0f;
    s6 = s->bz;
    u = m->c2 * s2 + q[1] * s5;
    s->by = q[2] * s2 + q[3] * s5;
    x = m->c2 * s3 + q[1] * s6 + 1.0f;
    s->bz = q[2] * s3 + q[3] * s6;
    w = (x + 0.5f + __builtin_fabsf(0.5f - x)) * 0.5f;
    n = t * t + u * u + w * w;
    inv = 1.0f / sqrtf(n);
    p = &s->ax;
    s->ax = t * inv;
    p[1] = u * inv;
    p[2] = w * inv;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(out, out + 3, p);
    r = out + 6;
    r[0] = s->ax;
    r[1] = p[1];
    r[2] = p[2];
}
