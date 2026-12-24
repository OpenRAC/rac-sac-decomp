/* GCSCORVETTE_LookAt__FP17GCSCORVETTE_ActorPC4VEC3fff -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the corvette's aim direction toward dir, with the yaw limited around
 * a centre angle and the pitch limited around level flight.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_104608.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} V3;

extern float D_L24_003A30A8[];

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(V3 *out, float *m, V3 *v, int flag);
extern void VEC_DirToYawPitch__FPfT0PC4VEC3(float *yaw, float *pitch, V3 *dir);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(V3 *out, float *m, V3 *v);

static __inline__ float Wrap(float a)
{
    if (a > 3.1415927f) {
        a = a - 6.2831855f;
    } else if (a < -3.1415927f) {
        a = a + 6.2831855f;
    }
    return a;
}

static __inline__ float ClampSym(float x, float lim)
{
    float t;
    float l2;

    t = (x - lim) + fabsf(lim + x);
    l2 = lim + lim;
    return ((t + l2) - fabsf(l2 - t)) * 0.25f;
}

static __inline__ float SinFromCos(float a, float c)
{
    float ss = sqrtf(1.0f - c * c);

    if (a < 0.0f) {
        ss = -ss;
    }
    return ss;
}
static __inline__ void DirFromAngles(V3 *out, float yaw, float pitch)
{
    float c1;
    float s1;
    float c2;
    float s2;

    c1 = cosf(yaw);
    s1 = SinFromCos(yaw, c1);
    c2 = cosf(pitch);
    s2 = SinFromCos(pitch, c2);
    out->x = c2 * s1;
    out->z = c2 * c1;
    out->y = -s2;
}

void GCSCORVETTE_LookAt__FP17GCSCORVETTE_ActorPC4VEC3fff(char *self, V3 *dir, float yaw0, float limYaw, float limPitch)
{
    V3 v;
    float *m;
    float yaw;
    float pitch;
    float d;

    m = D_L24_003A30A8;
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&v, m, dir, 0);
    VEC_DirToYawPitch__FPfT0PC4VEC3(&yaw, &pitch, &v);
    d = Wrap(yaw - yaw0);
    yaw = Wrap(ClampSym(d, limYaw) + yaw0);
    pitch = ClampSym(pitch, limPitch);
    DirFromAngles(&v, yaw, pitch);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3((V3 *)(self + 0x254), m, &v);
}
