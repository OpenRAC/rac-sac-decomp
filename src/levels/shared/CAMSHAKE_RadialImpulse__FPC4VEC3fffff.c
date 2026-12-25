/* CAMSHAKE_RadialImpulse__FPC4VEC3fffff -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an impulse to the camera shake velocity when the camera is inside the
 * outer radius of a source: a push away from the source and a kick in a random
 * direction, both fading between the inner and the outer radius.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 forward;
    VEC4 pos;                /* 0x30 */
} MATRIX4;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern VEC3 D_L01_0031A65C;
extern int rand(void);
extern float sqrtf(float x);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Sub(VEC3 *out, const VEC4 *a, const VEC3 *b)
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

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float a = (float)rand();
    float b = (float)rand();

    MU_RandSeedDirectionVec3__FP4VEC3ff(out, a, b);
}

void CAMSHAKE_RadialImpulse__FPC4VEC3fffff(const VEC3 *source, float innerRadius, float outerRadius,
                                           float push, float minKick, float maxKick)
{
    MATRIX4 *camera = GetCameraMatrix();
    VEC3 delta;
    VEC3 impulse;
    VEC3 direction;
    VEC3 kick;
    float distance;

    if (camera == 0)
        return;
    Sub(&delta, &camera->pos, source);
    distance = LengthSquared(&delta);
    if (distance < outerRadius) {
        minKick = RandomRange(minKick, maxKick);
        if (innerRadius < distance) {
            float fade = 1.0f - (distance - innerRadius) / (outerRadius - innerRadius);

            push *= fade;
            minKick *= fade;
        }
        if (distance < 0.001f * 0.001f) {
            Set(&impulse, 0.0f, push, 0.0f);
        } else {
            float length = Sqrt(distance);
            float inverse = 1.0f / length;

            Scale(&impulse, &delta, push * inverse);
        }
        RandomDirection(&direction);
        Scale(&kick, &direction, minKick);
        Add(&D_L01_0031A65C, &D_L01_0031A65C, &impulse);
        Add(&D_L01_0031A65C, &D_L01_0031A65C, &kick);
    }
}
