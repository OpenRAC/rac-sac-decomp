/* func_L01_00F658 -- 856 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places the camera behind its target. The distance follows the wanted distance with a damped spring and is
 * cut when something is in the way, the near plane comes closer next to a wall, and the camera then looks
 * along the direction that was found. Returns whether the view was blocked.
 *
 * The retail frame also holds one more vector behind the tested point that the code never reads
 * or writes; it is declared here as `unread`.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollSurfaceInfo {
    char pad_00[0x18];
} __attribute__((aligned(16))) CollSurfaceInfo;

typedef struct Camera {
    VEC3 left;                      /* 0x000 */
    float leftW;
    VEC3 up;                        /* 0x010 */
    float upW;
    VEC3 forward;                   /* 0x020 */
    float forwardW;
    VEC3 pos;                       /* 0x030 */
    float posW;
    char pad_40[0x20];
    VEC3 worldUp;                   /* 0x060 */
    float worldUpW;
    char pad_70[0x30];
    float pitch;                    /* 0x0A0 */
    char pad_A4[0x10];
    float yaw;                      /* 0x0B4 */
    char pad_B8[0x14];
    float distance;                 /* 0x0CC */
    float wantedDistance;           /* 0x0D0 */
    char pad_D4[4];
    float distanceSpeed;            /* 0x0D8 */
    char pad_DC[0x90];
    VEC3 target;                    /* 0x16C */
    char pad_178[0x13C];
    float minDistance;              /* 0x2B4 */
    char pad_2B8[0x8C];
    float wallNear;                 /* 0x344 */
    float wallFar;                  /* 0x348 */
    float nearPlane;                /* 0x34C */
    float wallNearPlane;            /* 0x350 */
} Camera;

extern Camera D_L01_002D5BA0;
extern void func_L01_00B538(VEC3 *pos, VEC3 *dir, const VEC3 *pivot, float pitch, float yaw, float distance);
extern int func_L01_00EDA0(void);
extern float func_L01_00ECC8(const VEC3 *target, const VEC3 *dir, float distance, float minDistance, float margin, float offset);

extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *outPos, CollSurfaceInfo *outInfo,
    const VEC3 *center, float radius, int include, int exclude, int flags, unsigned int layers, int testWorld);

extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *worldUp);

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Min(float a, float b)
{
    return (a + b - Abs(b - a)) * 0.5f;
}

/* The value, or zero if it is negative. */
static __inline__ float PosPart(float x)
{
    return (x + Abs(x)) * 0.5f;
}

/* The larger of two values, kept under a third one. */
static __inline__ float Clamp(float value, float low, float high)
{
    float twice = value + low + Abs(low - value);
    float highTwice = high + high;

    return (twice + highTwice - Abs(highTwice - twice)) * 0.25f;
}

/* One frame of a damped spring that pulls a value to its goal. */
static __inline__ float Spring(float value, float goal, float *speed)
{
    float offset = value - goal;
    float push = (*speed + offset * (1.5f * (1.0f / 25.0f))) * 0.9512294f;
    float rest = push + offset * 0.9512294f;

    *speed = push - rest * (1.5f * (1.0f / 25.0f));
    return rest + goal;
}

static __inline__ int IsLess(float a, float b)
{
    return a < b;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

/* Turns the camera to a direction. */
static __inline__ void LookAlong(Camera *camera, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&camera->left, &camera->up, forward, &camera->worldUp);
    Copy(&camera->forward, forward);
}

int func_L01_00F658(void)
{
    VEC3 pivot;
    VEC3 pos;
    VEC3 dir;
    VEC3 forward;
    VEC3 center;
    VEC3 unread;
    VEC3 out;
    CollSurfaceInfo info;
    float distance;
    float step;
    float speed;
    float depth;
    Camera *camera = &D_L01_002D5BA0;
    int blocked = 0;

    speed = camera->distanceSpeed;
    step = Spring(camera->distance, camera->wantedDistance, &speed);
    camera->distanceSpeed = PosPart(speed);
    distance = Clamp(step, camera->minDistance, camera->wantedDistance);
    AddScaled(&pivot, &camera->target, &camera->worldUp, 0.35f);
    camera->distance = distance;
    func_L01_00B538(&pos, &dir, &pivot, camera->pitch, camera->yaw, distance);
    if (func_L01_00EDA0() && camera->distance > 0.0f) {
        float reach = distance + 0.5f;
        float hit = func_L01_00ECC8(&pivot, &dir, reach, camera->minDistance, 0.0f, 0.0f);

        blocked = IsLess(hit, reach);
        if (blocked) {
            float cut = Min(reach - hit, distance - camera->minDistance);

            camera->distanceSpeed = 0.0f;
            AddScaled(&pos, &pos, &dir, -cut);
            camera->distance -= cut;
        }
    }
    Negate(&forward, &dir);
    Copy(&D_L01_002D5BA0.pos, &pos);
    Copy(&center, &pos);
    depth = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(&out, &info, &center,
        D_L01_002D5BA0.wallFar, 0x20, 0, 0x10, 0, 1);
    if (depth < D_L01_002D5BA0.wallFar) {
        float t = (depth - D_L01_002D5BA0.wallNear) * (1.0f / (D_L01_002D5BA0.wallFar - D_L01_002D5BA0.wallNear));

        t = PosPart(t);
        CAMERA_SetNearFarDepth__Fff(D_L01_002D5BA0.wallNearPlane + (D_L01_002D5BA0.nearPlane - D_L01_002D5BA0.wallNearPlane) * t,
            CAMERA_GetFarDepth__Fv());
    }
    LookAlong(&D_L01_002D5BA0, &forward);
    return blocked;
}
