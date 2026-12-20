/* GCSLANCER_AimAtTarget__FP15GCSLANCER_ActorPC4VEC3N21 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Orients the actor's basis toward a target point: forward from the point and the actor's anchor
 * (falling back to its stored axis when they coincide), then right/up from the reference vectors.
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1097F0.c.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 r[3];
} Basis;

typedef struct {
    char pad_00[0x78];
    float m[12];
    char pad_A8[0x1FC - 0xA8];
    char q1FC[1];
} Obj;

extern float D_L24_0025B6E0[];
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *a0, float *a1, float *a2);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(void *dst, Basis *src);

static __inline__ unsigned char NormTo(Vec3 *out, Vec3 *in)
{
    float d2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;
    if (d2 < 9.5367431640625e-07f)
        return 0;
    inv = 1.0f / sqrtf(d2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static __inline__ void NormRawTo(Vec3 *out, Vec3 *in)
{
    float inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ void Build(Obj *o, Vec3 *fwd, Vec3 *up, Vec3 *alt)
{
    Basis m;

    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m.r[0], &m.r[1], fwd, up, alt);
    m.r[2].x = fwd->x;
    m.r[2].y = fwd->y;
    m.r[2].z = fwd->z;
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(o->q1FC, &m);
}

void GCSLANCER_AimAtTarget__FP15GCSLANCER_ActorPC4VEC3N21(Obj *o, float *p, Vec3 *up, Vec3 *alt)
{
    Vec3 anchor;
    Vec3 d;
    Vec3 fwd;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3((float *)&anchor, o->m, D_L24_0025B6E0);
    d.x = p[0] - anchor.x;
    d.y = p[1] - anchor.y;
    d.z = p[2] - anchor.z;
    if (!NormTo(&fwd, &d))
        NormRawTo(&fwd, (Vec3 *)&o->m[6]);
    Build(o, &fwd, up, alt);
}
