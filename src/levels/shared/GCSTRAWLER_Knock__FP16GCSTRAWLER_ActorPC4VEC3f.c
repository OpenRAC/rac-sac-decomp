/* GCSTRAWLER_Knock__FP16GCSTRAWLER_ActorPC4VEC3f -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Knock reaction: offsets the actor along its two basis vectors by a random angle on
 * a circle scaled by five times the given radius, and hands the resulting vector to
 * the knock-motor impulse helper.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100B78.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xAC];
    Vec3 u;                  /* 0xAC */
    Vec3 v;                  /* 0xB8 */
    char pad_C4[0x4A4 - 0xC4];
    char motor_4A4[4];       /* 0x4A4 */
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

void GCSTRAWLER_Knock__FP16GCSTRAWLER_ActorPC4VEC3f(Obj *o, Vec3 *c, float radius)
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
    GCSENEMY_KnockMotorImpulse__FP31GCSENEMY_KnockMotorInstanceDataPC4VEC3(o->motor_4A4, out);
}
