/* GCSBOMBER_Knock__FP15GCSBOMBER_ActorPC4VEC3f -- 360 bytes. LEVEL24.REL:0x0C7018 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x0C70C4 (352 bytes linked)
 *
 * Ported from src/levels/15_giant_clank_metalis/LEVEL_15_100B78.c; the two
 * bodies are identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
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
