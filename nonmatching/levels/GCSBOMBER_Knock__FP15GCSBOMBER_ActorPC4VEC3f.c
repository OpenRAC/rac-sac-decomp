/* GCSBOMBER_Knock__FP15GCSBOMBER_ActorPC4VEC3f -- 360 bytes. LEVEL24.REL 0x0C7018 (2 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: dead store / redundant copy:: cp = &v[2].x; CopyVec(cp, &c->x);
 * copies c into v[2], which is never read afterwards. Without it: first
 * difference at body byte 0x0, 79 word(s) differ (copy moved before the
 * call, or removed).
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_100B78.c (commit 3470a58cb).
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
    char pad_00[0x60];
    Vec3 u;
    Vec3 v;
    char pad_78[0x404];
    char tail[4];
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

void GCSBOMBER_Knock__FP15GCSBOMBER_ActorPC4VEC3f(Obj *o, Vec3 *c, float radius)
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
    GCSENEMY_KnockMotorImpulse__FP31GCSENEMY_KnockMotorInstanceDataPC4VEC3(o->tail, out);
}
