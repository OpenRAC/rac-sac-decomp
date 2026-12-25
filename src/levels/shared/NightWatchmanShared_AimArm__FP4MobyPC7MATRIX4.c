/* NightWatchmanShared_AimArm__FP4MobyPC7MATRIX4 -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the arm rotation that points the flashlight along the spotlight
 * direction, with the hand rolled by sixty degrees.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];                            /* 0x00 */
} MATRIX3;

typedef struct QUAT {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} QUAT;

typedef struct WatchmanVars {
    char pad_00[0x08];
    VEC3 spotPos;                           /* 0x08 */
    VEC3 spotDir;                           /* 0x14 */
    VEC3 lampPos;                           /* 0x20 */
    char pad_2C[0x2C];
    QUAT armAim;                            /* 0x58 */
} WatchmanVars;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void MobyUtil_GetDesiredAimQuat__FP4QUATPC7MATRIX4PC7MATRIX3(QUAT *out, const MATRIX4 *bone, const MATRIX3 *aim);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void Combine(VEC3 *out, const VEC3 *a, float s, const VEC3 *b, float t)
{
    float ax = a->x * s;
    float ay = a->y * s;
    float az = a->z * s;
    float bx = b->x * t;
    float by = b->y * t;
    float bz = b->z * t;

    out->x = ax + bx;
    out->y = ay + by;
    out->z = az + bz;
}

void NightWatchmanShared_AimArm__FP4MobyPC7MATRIX4(Moby *moby, const MATRIX4 *bone)
{
    VEC3 side;
    VEC3 up;
    MATRIX3 aim;
    WatchmanVars *vars = moby->vars;
    VEC3 *dir = &vars->spotDir;

    Cross(&side, dir, &G_UpVector);
    Normalize(&side);
    Cross(&up, &side, dir);
    Normalize(&up);
    Copy(&aim.row[1], dir);
    Combine(&aim.row[2], &up, 0.5f, &side, -0.8660254f);
    Combine(&aim.row[0], &side, 0.5f, &up, 0.8660254f);
    MobyUtil_GetDesiredAimQuat__FP4QUATPC7MATRIX4PC7MATRIX3(&vars->armAim, bone, &aim);
}
