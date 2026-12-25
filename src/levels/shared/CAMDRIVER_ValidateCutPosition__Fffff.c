/* CAMDRIVER_ValidateCutPosition__Fffff -- 1268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether the camera could cut to a position given in polar form around
 * its target: nothing may block the way from the target to the start of the
 * collision segment, and the camera's sphere must fit there and fit along the
 * segment. Stores the tested shape and returns 1 when the position is free.
 * The scale of the two polar components is a length divided by itself, as in
 * the retail code.
 * The hit distance, hit position and surface that the collision calls fill in
 * are never read.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;             /* 0x00 */
    int pad_0C;
    void *moby;              /* 0x10 */
    int type;                /* 0x14 */
} CollSurfaceInfo;

typedef struct Basis {
    VEC3 right;
    VEC3 up;
    VEC3 forward;
} Basis;

typedef struct CamDriver {
    char pad_000[0x54];
    Basis basis;             /* 0x054 */
    char pad_078[0xD0 - 0x78];
    float maxDistance;       /* 0x0D0 */
    char pad_0D4[0x184 - 0xD4];
    VEC3 target;             /* 0x184 */
    char pad_190[0x28C - 0x190];
    float nearRadius;        /* 0x28C */
    float farRadius;         /* 0x290 */
    char pad_294[0x2B4 - 0x294];
    float minLength;         /* 0x2B4 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;
extern VEC3 D_L01_0031A5C0;
extern VEC3 D_L01_0031A5D0;
extern VEC3 D_L01_0031A5E0;
extern VEC3 D_L01_0031A5F0;
extern float D_L01_0031A5FC;
extern float D_L01_0031A600;

extern float sqrtf(float x);
extern void func_L01_00AD50(VEC3 *out, const Basis *basis, const VEC3 *origin, float azimuth,
                            float lookUp, float distance, float height);
extern void func_L01_00EA58(VEC3 *start, VEC3 *end, const VEC3 *target, const VEC3 *position,
                            const VEC3 *dir, float scale);
extern float func_L01_00EBE0(const VEC3 *start, const VEC3 *dir, float length, float minLength,
                             float startRadius, float endRadius, float step, float tolerance);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *outPosition, CollSurfaceInfo *outInfo, const VEC3 *center, float radius, int flags,
    int arg6, int arg7, unsigned int arg8, int arg9);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return Sqrt(LengthSquared(v));
}

static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float length = Length(v);
    float inverse = 1.0f / length;

    Scale(out, v, inverse);
    return length;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

static __inline__ float NormalizeSafe(VEC3 *v)
{
    float square = LengthSquared(v);
    float length;
    float inverse;

    if (square < 9.5367431640625e-7f)
        return 0.0f;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ void GetPosition(VEC3 *out, const Basis *basis, const VEC3 *origin, float azimuth,
                                   float lookUp, float distance, float height)
{
    func_L01_00AD50(out, basis, origin, azimuth, lookUp, distance, height);
}

int CAMDRIVER_ValidateCutPosition__Fffff(float distance, float height, float azimuth, float lookUp)
{
    VEC3 target;
    VEC3 position;
    VEC3 dir;
    VEC3 start;
    VEC3 end;
    VEC3 delta;
    CollSurfaceInfo info;
    VEC3 ray;
    VEC3 segment;
    VEC3 hit;
    float hitDistance;
    const Basis *basis = &D_L01_002D5BA0.basis;
    float radius;
    float length;
    float scale;
    float minRatio;
    float ratio;
    float rayLength;
    float nearRadius;
    float farRadius;

    height -= 0.3f;
    AddScaled(&target, &D_L01_002D5BA0.target, &basis->up, 0.3f);
    radius = Sqrt(distance * distance + height * height);
    scale = radius / radius;
    minRatio = D_L01_002D5BA0.nearRadius / D_L01_002D5BA0.farRadius;
    ratio = Lerp(minRatio, 1.0f, radius / D_L01_002D5BA0.maxDistance);
    GetPosition(&position, basis, &target, azimuth, lookUp, distance * scale, height * scale);

    Sub(&delta, &position, &target);
    Normalize(&dir, &delta);
    func_L01_00EA58(&start, &end, &target, &position, &dir, ratio);

    Sub(&ray, &start, &target);
    rayLength = NormalizeSafe(&ray);
    if (rayLength >= 0.00001f) {
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
                &hitDistance, &info, &target, &ray, rayLength, 0x1860, 0, 0, 0))
            return 0;
    }

    Sub(&segment, &end, &start);
    length = Max(Normalize(&segment, &segment), D_L01_002D5BA0.minLength);
    nearRadius = D_L01_002D5BA0.nearRadius;
    farRadius = ratio * D_L01_002D5BA0.farRadius;
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
            &hit, &info, &start, nearRadius, 0x1020, 0, 0, 0, 1) < nearRadius)
        return 0;
    if (length <= func_L01_00EBE0(&start, &segment, length, D_L01_002D5BA0.minLength - 0.1f,
                                  nearRadius, farRadius, 0.1f, 0.01f)) {
        D_L01_0031A5C0 = target;
        D_L01_0031A5D0 = start;
        D_L01_0031A5E0 = start;
        D_L01_0031A5F0 = end;
        D_L01_0031A5FC = nearRadius;
        D_L01_0031A600 = farRadius;
        return 1;
    }
    return 0;
}
