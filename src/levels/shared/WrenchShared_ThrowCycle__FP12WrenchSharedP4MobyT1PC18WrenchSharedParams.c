/* WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams -- 1648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the thrown wrench for one frame: spins it, slides it out to the target and back to the
 * thrower, draws its shadow, and tests it against mobys and the world. A hit on the way out turns
 * it around, and the first hit plays its effect. Returns true when the wrench is back.
 * The retail frame has room for four test points, of which two are set and read.
 * Behind the spin step, a check whether the spin has left the range from 0 to 1 has a result that
 * nothing reads, and the compiler removed it. In the retail code only the order shows it: the step
 * of the phase starts behind the store of the spin, where the two would otherwise be mixed.
 * The elapsed frames are asked for and not used, the camera is asked for twice, once for the test
 * and once for the value, and the fourth component of the sphere's center is set and never read, as
 * in the retail code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct WrenchShared {
    char pad_00[0x40];
    MATRIX4 matrix;                 /* 0x40 */
    float phase;                    /* 0x80 */
    float spin;                     /* 0x84 */
    VEC3 direction;                 /* 0x88 */
    char pad_94[4];
    VEC3 target;                    /* 0x98 */
    char pad_A4[0x22];
    unsigned char hitCount;         /* 0xC6 */
    char pad_C7;
    unsigned char returning;        /* 0xC8 */
    unsigned char hitSomething;     /* 0xC9 */
} WrenchShared;

typedef struct WrenchSharedParams {
    float phaseStep;                /* 0x00 */
    float spinStep;                 /* 0x04 */
} WrenchSharedParams;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

/* Moves the start of the throw, after it is turned by the spin and by the thrower's matrix. */
extern const VEC3 D_L03_002D9100;
/* How far below the wrench its shadow can fall. */
extern float D_L03_00302A44;
extern const VEC3 G_UpVector;
extern const MATRIX4 g_identityMatrix;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;

extern float sqrtf(float x);
extern float TIMER_GetElapsedFrames__Fv(void);
extern void VEC_ConstructRotZMat4__FP7MATRIX4f(MATRIX4 *out, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *in, float angle);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern int MOBY_RenderMobyShadowMap__FP4Mobyff(Moby *moby, float a, float b);
extern void MOBY_DrawShadowQuad__FPC4VEC3T0ff(const VEC3 *position, const VEC3 *normal, float radius, float height);
extern float MOBY_GetMeshRadius__FPC4Moby(const Moby *moby);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *surface, const VEC3 *from, float bottom, int mask, int flags);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC4 *surface, VEC4 *outside, VEC4 *normal, VEC4 *push, float *depth, CollSurfaceInfo *info,
    const VEC4 *point, float radius, int a, int b, int c, unsigned int d, int e);
extern float Wrench_Toss__Fff(float distance, float phase);
extern void WrenchShared_PlayHitSound__FP4Moby(Moby *wrench);
/* Shows the effect of a hit. */
extern void func_L03_161648(Moby *wrench, const void *position);
/* Hits the mobys at two points of the wrench; tells whether something solid was struck. */
extern int func_L03_161668(WrenchShared *self, Moby *wrench, Moby *thrower, VEC3 *points, const WrenchSharedParams *params);

static __inline__ unsigned char IntersectWorld(VEC4 *surface, VEC4 *outside, const VEC4 *point, float radius, int flags)
{
    VEC4 normal;
    VEC4 push;
    CollSurfaceInfo info;
    float depth;

    return MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        surface, outside, &normal, &push, &depth, &info, point, radius, flags, 0, 0, 0, 1);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->z = z;
    out->y = y;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float scale = length / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Measures the distance to the ground below a point. */
static __inline__ void CollideDown(float *drop, CollSurfaceInfo *ground, const VEC3 *from)
{
    MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(drop, ground, from, from->y - D_L03_00302A44, 0x28, 0);
}

/* Draws a round shadow on the ground when the moby has no shadow map. */
static __inline__ void DrawShadow(Moby *moby)
{
    float size = 72.0f;

    if (MOBY_RenderMobyShadowMap__FP4Mobyff(moby, size, 15.0f)) {
        CollSurfaceInfo ground;
        VEC3 position;
        float drop;
        float radius;

        ground.type = 0;
        drop = 50.0f;
        CollideDown(&drop, &ground, &moby->pos);
        if (ground.type != 0) {
            Copy(&position, &moby->pos);
            position.y -= drop + -0.001f;
            radius = MOBY_GetMeshRadius__FPC4Moby(moby);
            MOBY_DrawShadowQuad__FPC4VEC3T0ff(&position, &G_UpVector, radius, size);
        }
    }
}

static __inline__ const float *Min(const float *a, const float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static __inline__ float MinValue(float a, float b)
{
    return *Min(&a, &b);
}

/* Finds the point a part of the way from the start to the target of the throw. */
static __inline__ void LerpToTarget(VEC3 *out, const VEC3 *start, const WrenchShared *self, float t)
{
    out->x = (self->target.x - start->x) * t + start->x;
    out->y = (self->target.y - start->y) * t + start->y;
    out->z = (self->target.z - start->z) * t + start->z;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

/* The way back tests the mobys anew. */
static __inline__ void StartReturn(WrenchShared *self)
{
    if (!self->returning) {
        self->hitCount = 0;
        self->returning = 1;
    }
}

static __inline__ void TurnAround(WrenchShared *self)
{
    if (self->phase < 0.5f) {
        self->phase = 1.0f - self->phase;
        StartReturn(self);
    }
}

static __inline__ void PlayHit(WrenchShared *self, Moby *wrench, const void *position)
{
    func_L03_161648(wrench, position);
    self->hitSomething = 1;
    WrenchShared_PlayHitSound__FP4Moby(wrench);
}

int WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams(
    WrenchShared *self, Moby *wrench, Moby *thrower, const WrenchSharedParams *params)
{
    MATRIX4 rotation;
    VEC3 offset;
    VEC3 start;
    int finished = 0;
    int outOfRange;
    float distance;

    VEC_ConstructRotZMat4__FP7MATRIX4f(&rotation, self->spin);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1((MATRIX4 *)wrench, &rotation, &self->matrix);
    Set(&offset, D_L03_002D9100.x, D_L03_002D9100.y, D_L03_002D9100.z);
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&offset, &offset, self->spin);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&offset, (MATRIX4 *)thrower, &offset);
    TIMER_GetElapsedFrames__Fv();
    self->spin += params->spinStep;
    outOfRange = self->spin > 1.0f || self->spin < 0.0f;
    self->phase = MinValue(1.0f, self->phase + params->phaseStep);
    if (self->phase >= 0.5f) {
        Copy(&start, &thrower->pos);
        start.y += 0.3f;
    } else {
        Add(&start, (VEC3 *)&self->matrix.row[3], &offset);
    }
    distance = Wrench_Toss__Fff(1.0f, self->phase);
    LerpToTarget(&wrench->pos, &start, self, distance);
    if (self->phase >= 1.0f) {
        finished = 1;
    } else if (self->phase >= 0.5f) {
        StartReturn(self);
        if (DistanceSquared(&wrench->pos, &start) < 1.0f)
            finished = 1;
    }

    DrawShadow(wrench);
    {
        VEC3 points[4];

        AddScaled(&points[0], &wrench->pos, &wrench->right, 0.25f);
        AddScaled(&points[1], &wrench->pos, &wrench->right, -0.25f);
        if (func_L03_161668(self, wrench, thrower, points, params)) {
            TurnAround(self);
            if (!self->hitSomething)
                PlayHit(self, wrench, &wrench->pos);
        } else {
            VEC4 center;
            VEC4 outside;

            Copy((VEC3 *)&center, &wrench->pos);
            center.w = 0.3f;
            if (IntersectWorld(&center, &outside, &center, 0.3f, 0x828)) {
                if (outside.y - wrench->pos.y > -0.001f) {
                    Copy(&wrench->pos, (VEC3 *)&center);
                    TurnAround(self);
                    if (!self->hitSomething) {
                        const MATRIX4 *camera = GetCameraMatrix() ? GetCameraMatrix() : &g_identityMatrix;
                        VEC4 toCamera;

                        Subtract((VEC3 *)&toCamera, (VEC3 *)&camera->row[3], (VEC3 *)&outside);
                        SetLength((VEC3 *)&toCamera, 0.5f);
                        Add((VEC3 *)&outside, (VEC3 *)&outside, (VEC3 *)&toCamera);
                        PlayHit(self, wrench, &outside);
                    }
                } else {
                    wrench->pos.y = outside.y + 0.3f;
                }
            }
        }
    }
    return finished;
}
