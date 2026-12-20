/* GCSMAXI_Knock__FP13GCSMAXI_ActorPC4VEC3f -- 360 bytes. LEVEL24.REL 0x0D1CD8 (2 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * dead store / redundant copy and alias: CopyVec(cp, &c->x) into v[2]
 * through the alias `float *cp = &v[2].x;` (v[2] is never read); also a
 * float* helper over a Vec3.
 *
 * Knock reaction: offsets the actor along its two basis vectors by a random
 * angle on a circle scaled by five times the given radius, and hands the
 * resulting vector to the knock-motor impulse helper.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_100B78.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x3C];
    Vec3 u;                  /* 0x3C */
    Vec3 v;                  /* 0x48 */
    char pad_54[0x434 - 0x54];
    char motor_434[4];       /* 0x434 */
} Obj;

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *a, Vec3 *b, Vec3 *c);
extern void GCSENEMY_KnockMotorImpulse__FP31GCSENEMY_KnockMotorInstanceDataPC4VEC3(char *t, float *v);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void CopyVec(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void GCSMAXI_Knock__FP13GCSMAXI_ActorPC4VEC3f(Obj *o, Vec3 *c, float radius)
{
    Vec3 v[3];
    float out[3];
    float *cp;
    float k;
    float ang;
    float cs;
    float sn;

    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&v[0], &v[1], c);
    cp = &v[2].x;
    CopyVec(cp, &c->x);
    k = radius * 5.0f;
    ang = (float)rand() * 2.925836239953128e-09f + -3.1415927410125732f;
    cs = cosf(ang);
    sn = sqrtf(1.0f - cs * cs);
    if (ang < 0.0f) {
        sn = -sn;
    }
    out[0] = o->u.x * (cs * k) + o->v.x * (sn * k);
    out[1] = o->u.y * (cs * k) + o->v.y * (sn * k);
    out[2] = o->u.z * (cs * k) + o->v.z * (sn * k);
    GCSENEMY_KnockMotorImpulse__FP31GCSENEMY_KnockMotorInstanceDataPC4VEC3(o->motor_434, out);
}
