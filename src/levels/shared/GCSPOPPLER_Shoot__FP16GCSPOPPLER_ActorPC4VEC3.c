/* GCSPOPPLER_Shoot__FP16GCSPOPPLER_ActorPC4VEC3 -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the gun of the actor from its muzzle: in the two scatter modes in a
 * random direction around its heading, otherwise straight at the target.
 * Adapted from rac-sac-decomp src/levels/shared/GCSMINI_Shoot__FP13GCSMINI_ActorPC4VEC3.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSPOPPLER_Gun {
    char pad_00[8];
    int id;                     /* 0x08 */
} GCSPOPPLER_Gun;

typedef struct GCSPOPPLER_Actor {
    char pad_00[0xDC];
    float basis[12];            /* 0xDC */
    char pad_10C[0x148];
    GCSPOPPLER_Gun *gun;        /* 0x254 */
} GCSPOPPLER_Actor;

extern const VEC3 D_L24_0025C140;

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const float *m, const VEC3 *v);
extern void MU_RandSeedDirectionVec3__FP4VEC3ffff(VEC3 *out, float min, float max, float seed0, float seed1);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const float *m, const VEC3 *v);
extern void GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(int gun, const VEC3 *pos, const VEC3 *dir);

static __inline__ unsigned char SafeNormalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.536743e-7f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void Scatter(const float *basis, VEC3 *dir, VEC3 *local)
{
    MU_RandSeedDirectionVec3__FP4VEC3ffff(local, 0.17f, 0.71f, (float)rand(), (float)rand());
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(dir, basis, local);
}

void GCSPOPPLER_Shoot__FP16GCSPOPPLER_ActorPC4VEC3(GCSPOPPLER_Actor *self, const VEC3 *target)
{
    VEC3 muzzle;
    VEC3 dir;
    VEC3 offset;
    GCSPOPPLER_Gun *gun = self->gun;
    int id;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&muzzle, self->basis, &D_L24_0025C140);
    id = gun->id;
    if (id == 4 || id == 5) {
        Scatter(self->basis, &dir, &offset);
        Normalize(&dir);
    } else {
        offset.x = target->x - muzzle.x;
        offset.y = target->y - muzzle.y;
        offset.z = target->z - muzzle.z;
        if (!SafeNormalize(&dir, &offset))
            return;
    }
    GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(id, &muzzle, &dir);
}
