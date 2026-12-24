/* GCSHIP_SetLocalCenter__FPC4VEC3 -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the ship at a point of the camera space. The ship turns with the
 * direction from the camera pivot to that point, with the yaw reduced to three
 * quarters, and then leans by its two tilt values.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_135DE8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct {
    char pad_00[0x60];
    VEC3 pivot; /* 0x60 */
} Camera;

typedef struct {
    char pad_00[0x84];
    VEC3 localCenter; /* 0x084 */
    char pad_90[0xC];
    MATRIX43 world;   /* 0x09C */
    char pad_CC[0x3C];
    float tiltX;      /* 0x108 */
    char pad_10C[8];
    float tiltY;      /* 0x114 */
} GCSHIP;

extern Camera D_L24_003A3078;
extern GCSHIP g_gcship;
extern VEC3 G_AtVector;
extern VEC3 D_L24_003A2EC8;

extern float sqrtf(float x);
extern float asinf(float x);
extern float cosf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, Camera *m, const VEC3 *v);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out, Camera *m, VEC3 *v, int hint);
extern void VEC_DirToYawPitch__FPfT0PC4VEC3(float *yaw, float *pitch, VEC3 *direction);
extern void VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(MATRIX43 *out, float yaw, float pitch);
extern void MatrixMul__FP7MATRIX3PC7MATRIX3T1(MATRIX43 *out, MATRIX43 *a, Camera *b);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *side, VEC3 *up, VEC3 *forward, VEC3 *reference);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, MATRIX43 *a, MATRIX43 *b);

static __inline__ void Copy(VEC3 *out, VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Sub(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC3 *out, float s, VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void NormalizeOr(VEC3 *out, VEC3 *v, VEC3 *fallback)
{
    float lengthSq = LengthSq(v);

    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        Scale(out, 1.0f / sqrtf(lengthSq), v);
    }
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sineSq = 1.0f - cosine * cosine;
    float sine = sqrtf(sineSq);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void MakeBasis(MATRIX43 *out, VEC3 *forward, VEC3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&out->row[0], &out->row[1], forward, up);
    Copy(&out->row[2], forward);
    Set(&out->pos, 0.0f, 0.0f, 0.0f);
}

void GCSHIP_SetLocalCenter__FPC4VEC3(const VEC3 *center)
{
    Camera *camera = &D_L24_003A3078;
    MATRIX43 *world = &g_gcship.world;
    VEC3 *pivot;
    VEC3 pos;
    VEC3 offset;
    VEC3 local;
    VEC3 direction;
    MATRIX43 turn;
    VEC3 tilt;
    VEC3 forward;
    MATRIX43 lean;
    VEC3 up;
    float yaw;
    float pitch;
    float angle;
    float cosine;

    g_gcship.localCenter = *center;
    pivot = &camera->pivot;
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&pos, camera, center);
    Sub(&offset, &pos, pivot);
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&local, camera, &offset, 0);
    NormalizeOr(&direction, &local, &G_AtVector);
    VEC_DirToYawPitch__FPfT0PC4VEC3(&yaw, &pitch, &direction);
    yaw *= 0.75f;
    VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(&turn, yaw, pitch);
    MatrixMul__FP7MATRIX3PC7MATRIX3T1(world, &turn, camera);
    world->pos = pos;
    Set(&tilt, g_gcship.tiltX, g_gcship.tiltY, 1.0f);
    Scale(&forward, 1.0f / sqrtf(LengthSq(&tilt)), &tilt);
    angle = asinf(forward.x);
    cosine = cosf(angle);
    Set(&up, SinFromCos(angle, cosine), cosine, 0.0f);
    MakeBasis(&lean, &forward, &up);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(world, &lean, world);
    D_L24_003A2EC8 = pos;
}
