/* GCSMINI_AimAtTarget__FP13GCSMINI_ActorPC4VEC3 -- 260 bytes. LEVEL24.REL 0x0D8050 (2 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0xCE; 8 of 65 words differ.
 * The computation matches up to the final normalisation stores. Retail
 * reloads the z component after storing the x and y results and stores y
 * before z; the attempt reloads z earlier, interleaved with the multiplies,
 * and stores z before y. Class: instruction scheduling.
 *
 * Transforms the aim offset by the actor's matrix and stores into the actor
 * the unit direction from that point to the target, unless the two points
 * coincide.
 *
 * Reopen with the difference vector as a small struct or the normalisation
 * split into a helper, so that the z component's reload falls after the x
 * and y stores as in retail.
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct GCSMINI_Actor {
    char pad_00[0xDC];
    MATRIX43 mtx_DC; /* 0xDC */
    char pad_10C[0x238 - 0x10C];
    VEC3 aim_238; /* 0x238 */
} GCSMINI_Actor;

extern VEC3 D_L24_0025C098;
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *dst, const MATRIX43 *mtx, const VEC3 *src);

void GCSMINI_AimAtTarget__FP13GCSMINI_ActorPC4VEC3(GCSMINI_Actor *self, const VEC3 *p)
{
    VEC3 *out = &self->aim_238;
    float a[3];
    float d[3];
    float l;
    float inv;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(a, &self->mtx_DC, &D_L24_0025C098);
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
