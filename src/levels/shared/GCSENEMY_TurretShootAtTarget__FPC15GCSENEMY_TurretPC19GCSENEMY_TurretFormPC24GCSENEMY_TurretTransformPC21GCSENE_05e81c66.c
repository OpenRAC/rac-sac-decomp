/* GCSENEMY_TurretShootAtTarget__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43iPC4VEC3 -- 1320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires one muzzle of a turret at a target: straight along the barrel, or
 * bent toward the target within the turret's limits. Holds fire when the
 * target lies too far from the line of fire.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSENEMY_Turret GCSENEMY_Turret;

typedef struct GCSENEMY_TurretForm {
    int aimMode;                            /* 0x00 */
    char pad_04[0x2C];
    VEC3 muzzle[1];                         /* 0x30 */
    char pad_3C[0x44];
    float minCosine;                        /* 0x80 */
    char pad_84[0xC];
    float minAngle;                         /* 0x90 */
    float maxAngle;                         /* 0x94 */
} GCSENEMY_TurretForm;

typedef struct GCSENEMY_TurretTransform {
    char pad_00[0x1E0];
    MATRIX43 pitch;                         /* 0x1E0 */
} GCSENEMY_TurretTransform;

typedef struct GCSENEMY_TurretConfig {
    int gun;                                /* 0x00 */
} GCSENEMY_TurretConfig;

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void VEC_InvertMat3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(MATRIX43 *out, const MATRIX43 *m, int hint);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float asinf(float x);
extern float cosf(float x);
extern float fabsf(float x);
extern void GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(int gun, const VEC3 *pos, const VEC3 *dir);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(Dot(v, v));
    float inv = 1.0f / length;

    Scale(out, v, inv);
}

/* Fails, leaving the result alone, when the vector is too short. */
static __inline__ unsigned char TryNormalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = Dot(v, v);
    float length;
    float inv;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    Scale(out, v, inv);
    return 1;
}

static __inline__ float ClampAngle(float x, float low, float high)
{
    float sum = x + low + fabsf(low - x);

    high = high + high;
    return (sum + high - fabsf(high - sum)) * 0.25f;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void GCSENEMY_TurretShootAtTarget__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43iPC4VEC3(
    const GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form, const GCSENEMY_TurretTransform *transform,
    const GCSENEMY_TurretConfig *config, const MATRIX43 *world, int index, const VEC3 *target)
{
    VEC3 muzzle;
    VEC3 toTarget;
    VEC3 dir;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&muzzle, &transform->pitch, &form->muzzle[index]);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&muzzle, world, &muzzle);
    Subtract(&toTarget, target, &muzzle);
    switch (form->aimMode) {
    case 1: {
        MATRIX43 barrel;
        MATRIX43 inverse;
        VEC3 local;
        VEC3 aim;
        VEC3 bent;
        {
            float x, y, z;
            float yaw, pitch;
            float yawSin, yawCos, pitchSin, pitchCos;

            MatrixMul__FP8MATRIX43PC8MATRIX43T1(&barrel, &transform->pitch, world);
            VEC_InvertMat3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(&inverse, &barrel, 0);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&local, (const MATRIX3 *)&inverse, &toTarget);
            if (!TryNormalize(&aim, &local))
                return;
            x = aim.x;
            y = aim.y;
            z = aim.z;
            yaw = atan2f(y, x);
            pitch = -asinf(z);
            yaw = ClampAngle(yaw, form->minAngle, form->maxAngle);
            SinCos(yaw, &yawSin, &yawCos);
            SinCos(pitch, &pitchSin, &pitchCos);
            bent.x = pitchCos * yawCos;
            bent.y = pitchCos * yawSin;
            bent.z = -pitchSin;
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, (const MATRIX3 *)&barrel, &bent);
            Normalize(&dir, &dir);
        }
        break;
    }
    case 0:
    case 2:
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, (const MATRIX3 *)world, &transform->pitch.row[1]);
        Normalize(&dir, &dir);
        break;
    }
    {
        VEC3 line;

        if (TryNormalize(&line, &toTarget) && Dot(&line, &dir) < form->minCosine)
            return;
    }
    GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(config->gun, &muzzle, &dir);
}
