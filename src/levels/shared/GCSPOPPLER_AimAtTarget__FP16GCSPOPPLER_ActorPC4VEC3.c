/* GCSPOPPLER_AimAtTarget__FP16GCSPOPPLER_ActorPC4VEC3 -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms the aim offset by the actor's matrix and stores into the actor
 * the unit direction from that point to the target, unless the two points
 * coincide.
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct GCSPOPPLER_Actor {
    char pad_00[0xDC];
    MATRIX43 mtx_DC; /* 0xDC */
    char pad_10C[0x238 - 0x10C];
    VEC3 aim_238; /* 0x238 */
} GCSPOPPLER_Actor;

extern VEC3 D_L24_0025C140;
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *dst, const MATRIX43 *mtx, const VEC3 *src);

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

void GCSPOPPLER_AimAtTarget__FP16GCSPOPPLER_ActorPC4VEC3(GCSPOPPLER_Actor *self, const VEC3 *p)
{
    VEC3 a;
    VEC3 d;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&a, &self->mtx_DC, &D_L24_0025C140);
    d.x = p->x - a.x;
    d.y = p->y - a.y;
    d.z = p->z - a.z;
    Normalize(&self->aim_238, &d);
}
