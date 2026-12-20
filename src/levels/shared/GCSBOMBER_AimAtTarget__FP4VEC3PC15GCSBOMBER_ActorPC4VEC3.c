/* GCSBOMBER_AimAtTarget__FP4VEC3PC15GCSBOMBER_ActorPC4VEC3 -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms the bomber's aim offset by its matrix and writes the unit
 * direction from that point to the target, unless the two points coincide.
 */
/* Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1007F0.c. */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct GCSBOMBER_Actor {
    char pad_00[0xC0];
    MATRIX43 mtx_C0; /* 0xC0 */
} GCSBOMBER_Actor;

extern VEC3 D_L24_0025AEA0;
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *dst, const MATRIX43 *mtx, const VEC3 *src);

void GCSBOMBER_AimAtTarget__FP4VEC3PC15GCSBOMBER_ActorPC4VEC3(VEC3 *out, const GCSBOMBER_Actor *actor, const VEC3 *p)
{
    float a[3];
    float d[3];
    float l;
    float inv;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(a, &actor->mtx_C0, &D_L24_0025AEA0);
    d[0] = p->x - a[0];
    d[1] = p->y - a[1];
    d[2] = p->z - a[2];
    l = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (l < 9.5367431640625e-7f)
        return;
    inv = 1.0f / sqrtf(l);
    out->x = inv * d[0];
    out->y = inv * d[1];
    out->z = inv * d[2];
}
