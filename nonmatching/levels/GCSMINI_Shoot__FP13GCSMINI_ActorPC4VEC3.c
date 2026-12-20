/* GCSMINI_Shoot__FP13GCSMINI_ActorPC4VEC3 -- 548 bytes. LEVEL24.REL 0x0D8158 (2 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x8; 24 of 137 words differ.
 * The frame size and the vector arithmetic match, but the saved-register
 * assignment differs. The attempt hoists the address of the scratch vector
 * into a saved register and keeps the target pointer there, with the mode
 * in another, while retail keeps the target, the basis address and the mode
 * in different saved registers and reuses one for the loaded gun pointer.
 * That shifts the prologue saves, several operand registers and the final
 * branch form (retail uses a branch-likely with a filled slot). Mismatch
 * class: register allocation, with some resulting scheduling differences.
 *
 * Computes a muzzle position from the actor's basis matrix, then picks a
 * firing direction: a randomly jittered direction rotated through the basis
 * for two gun modes, otherwise the normalised direction toward the target
 * point (returning without firing if that vector is degenerate). It then
 * fires through the enemy shoot routine.
 *
 * Reopen with the scratch vector declared inside each branch (or the mode
 * read after the first call) so its address is not shared across both arms
 * and hoisted, which should free the saved register that retail uses for
 * the mode.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[8];
    int mode; /* 0x08 */
} GCSMINI_Gun;

typedef struct {
    char pad_00[0xDC];
    float basis[12]; /* 0xDC */
    char pad_10C[0x254 - 0x10C];
    GCSMINI_Gun *gun; /* 0x254 */
} GCSMINI_Actor;

extern float D_L24_0025C098[];
extern int rand(void);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(Vec3 *out, float *m, float *v);
extern void MU_RandSeedDirectionVec3__FP4VEC3ffff(Vec3 *out, float a, float b, float c, float d);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, float *m, Vec3 *v);
extern void GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(int gun, Vec3 *pos, Vec3 *dir);

static __inline__ unsigned char NormTo(Vec3 *out, Vec3 *in)
{
    float d2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;
    if (d2 < 9.536743e-7f)
        return 0;
    inv = 1.0f / sqrtf(d2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static __inline__ void NormRaw(Vec3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void GCSMINI_Shoot__FP13GCSMINI_ActorPC4VEC3(GCSMINI_Actor *self, Vec3 *target)
{
    Vec3 p;
    Vec3 dir;
    Vec3 tmp;
    int mode = self->gun->mode;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&p, self->basis, D_L24_0025C098);
    if ((unsigned int)(mode - 4) < 2) {
        MU_RandSeedDirectionVec3__FP4VEC3ffff(&tmp, 0.17f, 0.71f, (float)rand(), (float)rand());
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, self->basis, &tmp);
        NormRaw(&dir);
    } else {
        tmp.x = target->x - p.x;
        tmp.y = target->y - p.y;
        tmp.z = target->z - p.z;
        if (!NormTo(&dir, &tmp))
            return;
    }
    GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(mode, &p, &dir);
}
