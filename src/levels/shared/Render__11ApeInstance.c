/* Render__11ApeInstance -- 1312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws an object instance once a frame. Hidden instances and instances out of the view or too far
 * away are left out, unless their shadow can still be seen. The instance may turn towards the
 * camera, stay parallel to it or follow it like a background; the result, the colours and the flags
 * are gathered in one block that the geometry and the bones read.
 */

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));

typedef struct VfMem { vfreg v; } VfMem;
/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}
static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI)));
/* Loads the argument of the vector program that tests a sphere against the view, runs the program
   and reads the answer: which side of the view the sphere is on, in the low half. */
static __inline__ int EeVuTestSphere(const void *sphere)
{
    int r;

    __asm__ __volatile__(".set noreorder\n\tlqc2 $vf1,0(%1)\n\tvcallms aglPs2VU0Render_TestSphere\n\tcfc2.i %0,$vi1\n\t.set reorder" : "=r"(r) : "r"(sphere));
    r = (short)r;
    return r;
}

typedef unsigned long u64;
typedef struct ApeRGBA { unsigned char c[4]; } ApeRGBA;
typedef struct AVec4 { float x, y, z, w; } AVec4;

typedef struct AglRenderTarget {
    char pad_00[0x100];
    AMtx view;                      /* 0x100 */
    char pad_140[0x30];
    AVec3 position;                 /* 0x170 */
} AglRenderTarget;

typedef struct AglTopologyRenderParams {
    AMtx mtx;                       /* 0x00 */
    union {
        u64 bits;
        struct {
            void *lights;           /* 0x40 */
            int zero;
        } w;
        struct {
            int lights;
            signed char blendAlpha; /* 0x44 */
            unsigned char hiLite;   /* 0x45 */
            unsigned char sortLayer; /* 0x46 */
            unsigned char flags;    /* 0x47 */
        } b;
    } u;
    ApeRGBA color;                  /* 0x48 */
    unsigned int meshVisMask;       /* 0x4C */
    void *bones;                    /* 0x50 */
    int boneCount;                  /* 0x54 */
    unsigned char field_58;         /* 0x58 */
    unsigned char field_59;         /* 0x59 */
    int field_5C;                   /* 0x5C */
} AglTopologyRenderParams;

struct ApeInstance;
typedef struct ApeSkeleton { char pad_00[0x2C]; unsigned short boneCount; } ApeSkeleton;
typedef struct ApeInstanceCBData {
    int kind;                       /* 0x00 */
    void *user;                     /* 0x04 */
    AglTopologyRenderParams *params; /* 0x08 */
} ApeInstanceCBData;

typedef struct ApeInstanceVtbl {
    char pad_00[0x18];
    short nameDelta;                /* 0x18 */
    const char *(*getName)(void *self); /* 0x1C */
    char pad_20[0x18];
    short skeletonDelta;            /* 0x38 */
    ApeSkeleton *(*getSkeleton)(void *self); /* 0x3C */
    short renderedDelta;            /* 0x40 */
    void (*setRendered)(void *self, unsigned int time); /* 0x44 */
} ApeInstanceVtbl;

typedef struct ApeIDefVtbl {
    char pad_00[0x28];
    short renderDelta;              /* 0x28 */
    int (*render)(void *self, AglTopologyRenderParams *params); /* 0x2C */
} ApeIDefVtbl;
typedef struct AglTopology AglTopology;
typedef struct ApeIDefBase {
    char pad_00[0xC];
    const ApeIDefVtbl *vtbl;        /* 0x0C */
    char pad_10[0x6C];
    AglTopology *topology;          /* 0x7C */
} ApeIDefBase;

typedef struct ApeInstance {
    char pad_00[0xC];
    const ApeInstanceVtbl *vtbl;    /* 0x0C */
    char pad_10[0x40];
    AMtx world;                     /* 0x50 */
    char pad_90[0x10];
    union {
        u64 bits;                   /* 0xA0 */
        struct {
            u64 low : 39;
            u64 facing : 2;
            u64 high : 23;
        } f;
        unsigned int w[2];
    } obj;
    char pad_A8[0x24];
    ApeIDefBase *def;               /* 0xCC */
    AVec4 sphere;                   /* 0xD0 */
    AVec4 ownSphere;                /* 0xE0 */
    struct ApeInstance *parent;     /* 0xF0 */
    char pad_F4[0x1C];
    void *lights;                   /* 0x110 */
    unsigned int lightGroup;        /* 0x114 */
    unsigned int meshVisMask;       /* 0x118 */
    char pad_11C[8];
    unsigned int visitTime;         /* 0x124 */
    unsigned int renderedTime;      /* 0x128 */
    float farZCullSqr;              /* 0x12C */
    union {
        u64 bits;                   /* 0x130 */
        struct {
            ApeRGBA color;          /* 0x130 */
            signed char blendAlpha; /* 0x134 */
            unsigned char sortLayer; /* 0x135 */
        } b;
    } u;
    char pad_138[8];
    void (*callback)(struct ApeInstance *self, ApeInstanceCBData *data); /* 0x140 */
    void *callbackUser;             /* 0x144 */
} ApeInstance;

extern unsigned int _12AglRenderMgr$s_renderTimestamp;
extern AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern AMtx D_FE_00225780;           /* the matrix of the camera */
extern AMtx D_FE_002516F0;           /* the placement as it is drawn; shared by all instances */
extern const char linkText_FE_134C70[];
extern const AVec3 _10AVec3Const$ZERO;
extern const AVec3 _10AVec3Const$UNIT_Y;
extern ApeInstance *ApeBaseObjCast__H1Z15ApeGeomInstance_Pv15ApeEBaseObjType_PX01(ApeInstance *p, int type);
extern float GetShadowExtrusionLength__11AglTopology(AglTopology *self);
extern void FindLights__11ApeInstance(ApeInstance *self);
extern AMtx *Transpose__4AMtx(AMtx *self);
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern AMtx *MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *out, const AVec3 *axis, float angle);
extern float atan2f(float y, float x);
extern char *Strstr__9ApeStringPCcT1(const char *text, const char *part);
extern int StrToInt__9ApeStringPCcUi(const char *text, unsigned int base);
extern const AMtx *GetBoneMtxArray__11ApeSkeleton(ApeSkeleton *self);
extern void AddBones__23AglTopologyRenderParamsPC4AMtxUi(AglTopologyRenderParams *self, const AMtx *bones, unsigned int count);
extern ApeInstance *GetRoot__6ApeObj(ApeInstance *self);
extern void ProcessDebugFlags__C6ApeObj(const ApeInstance *self);

/* The view that is tested is the one the vector program already holds. */
static __inline__ int TestSphere(const AglRenderTarget *self, const AVec4 *sphere)
{
    return EeVuTestSphere(sphere);
}

static __inline__ const AVec4 *GetSphere(const ApeInstance *self)
{
    return &self->sphere;
}

static __inline__ const AVec4 *GetOwnSphere(const ApeInstance *self)
{
    return &self->ownSphere;
}

static __inline__ int IsShadowCaster(const ApeInstance *self)
{
    return (unsigned char)(self->u.bits >> 50) & 1;
}

static __inline__ int GetFogGroup(const ApeInstance *self)
{
    return (unsigned char)(self->u.bits >> 48) & 1;
}

static __inline__ int GetShadowEnable(const ApeInstance *self)
{
    return (unsigned char)(self->u.bits >> 49) & 1;
}

static __inline__ void SetVec4(AVec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void CopyVec4(AVec4 *out, const AVec4 *in)
{
    SetVec4(out, in->x, in->y, in->z, in->w);
}

static __inline__ const AVec3 *GetPosition(const AMtx *m)
{
    return &m->r[3];
}

static __inline__ const AMtx *GetWorld(const ApeInstance *self)
{
    return &self->world;
}

static __inline__ float DistanceSqr(const AVec3 *a, const AVec3 *b)
{
    AVec4 d;

    EeVuStore(&d, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    return EeDot3(d.x, d.y, d.z, d.x, d.y, d.z);
}

static __inline__ void CopyRow(AVec3 *out, const AVec3 *in)
{
    *(u128 *)out = *(const u128 *)in;
}

static __inline__ void SetBlendAlpha(AglTopologyRenderParams *self, int alpha)
{
    self->u.b.blendAlpha = alpha;
}

static __inline__ void Params_Construct(AglTopologyRenderParams *self)
{
    self->u.w.zero = 0;
    self->meshVisMask = 0;
    self->bones = 0;
    self->boneCount = 0;
    self->field_58 = 0;
    self->field_59 = 0;
    self->field_5C = 0;
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    CopyRow(&out->r[0], &in->r[0]);
    CopyRow(&out->r[1], &in->r[1]);
    CopyRow(&out->r[2], &in->r[2]);
    CopyRow(&out->r[3], &in->r[3]);
}

static __inline__ void SetPosition(AMtx *out, const AVec3 *position)
{
    CopyRow(&out->r[3], position);
}

static __inline__ void SetLighting(AglTopologyRenderParams *self, void *lights, int alpha)
{
    self->u.w.lights = lights;
    self->u.b.blendAlpha = alpha;
}

static __inline__ unsigned long GetFacing(const ApeInstance *self)
{
    return (self->obj.bits >> 39) & 3;
}

/* Takes the turn of the camera out of a matrix, so that the object looks straight at the view. */
static __inline__ void TurnToView(AMtx *out, const AMtx *world)
{
    AMtx turn;

    CopyMatrix(&turn, &_12AglRenderMgr$s_pRenderTarget->view);
    Transpose__4AMtx(&turn);
    SetPosition(&turn, &_10AVec3Const$ZERO);
    Mul__4AMtxRC4AMtxT1(out, world, &turn);
}

/* The same around the vertical axis only. */
static __inline__ void TurnAround(AMtx *out, const AMtx *world)
{
    AMtx turn;
    float angle = -atan2f(_12AglRenderMgr$s_pRenderTarget->view.r[2].x, _12AglRenderMgr$s_pRenderTarget->view.r[2].z);

    MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(&turn, &_10AVec3Const$UNIT_Y, angle);
    Mul__4AMtxRC4AMtxT1(out, world, &turn);
}

/* Moves with the camera, by a part of its way along the ground. */
static __inline__ void FollowCamera(AMtx *out, float scale)
{
    AVec4 position;

    *(u128 *)&position = *(const u128 *)&_12AglRenderMgr$s_pRenderTarget->position;
    position.x *= scale;
    position.z *= scale;
    *(u128 *)&out->r[3] = *(u128 *)&position;
}

/* An attribute of the EE compiler: save register $20 in 128 bits. The retail code saves this one
   register so and the others in 64 bits. $20 holds the answer of the first view test, an int, which
   gives no reason for it. The attribute reproduces the save; what caused it is not known. */
void Render__11ApeInstance(ApeInstance *self) __attribute__((register_precision($20, 128)));

void Render__11ApeInstance(ApeInstance *self)
{
    unsigned int now = _12AglRenderMgr$s_renderTimestamp;
    int clip;
    const AMtx *world;
    ApeIDefBase *def;

    if (self->visitTime == now)
        return;
    self->visitTime = now;
    if (!(self->obj.bits & (1UL << 32)))
        return;
    {
        const AglRenderTarget *target = _12AglRenderMgr$s_pRenderTarget;

        clip = TestSphere(target, GetSphere(self));
    }
    if (clip == -1) {
        ApeInstance *geom;
        AVec4 sphere;
        const AVec4 *own;
        float radius;

        if (!IsShadowCaster(self))
            return;
        geom = ApeBaseObjCast__H1Z15ApeGeomInstance_Pv15ApeEBaseObjType_PX01(self, 6);
        own = GetOwnSphere(self);
        sphere.x = own->x;
        sphere.y = own->y;
        sphere.z = own->z;
        radius = own->w;
        sphere.w = radius;
        sphere.w = radius + GetShadowExtrusionLength__11AglTopology(geom->def->topology);
        if (TestSphere(_12AglRenderMgr$s_pRenderTarget, &sphere) == clip)
            return;
    }
    if (DistanceSqr(GetPosition(GetWorld(self)), GetPosition(&D_FE_00225780)) >= self->farZCullSqr)
        return;
    def = self->def;
    if (def == 0)
        return;
    FindLights__11ApeInstance(self);
    world = GetWorld(self);
    switch (GetFacing(self)) {
    case 1: {
        AMtx *out = &D_FE_002516F0;

        TurnToView(out, world);
        CopyRow(&out->r[3], &self->world.r[3]);
        world = out;
        break;
    }
    case 2: {
        AMtx *out = &D_FE_002516F0;

        TurnAround(out, world);
        CopyRow(&out->r[3], &self->world.r[3]);
        world = out;
        break;
    }
    case 3: {
        AMtx *out = &D_FE_002516F0;
        float scale = 1.0f;
        const char *link;

        CopyRow(&out->r[0], &self->world.r[0]);
        CopyRow(&out->r[1], &self->world.r[1]);
        CopyRow(&out->r[2], &self->world.r[2]);
        link = Strstr__9ApeStringPCcT1(self->vtbl->getName((char *)self + self->vtbl->nameDelta), linkText_FE_134C70);
        if (link)
            scale = (float)(StrToInt__9ApeStringPCcUi(link + 6, 10) & 0xFF) * 0.01f;
        FollowCamera(out, scale);
        world = out;
        break;
    }
    }
    {
        AglTopologyRenderParams params;
        ApeSkeleton *skeleton;
        int alpha;

        CopyRow(&params.mtx.r[0], &world->r[0]);
        CopyRow(&params.mtx.r[1], &world->r[1]);
        CopyRow(&params.mtx.r[2], &world->r[2]);
        CopyRow(&params.mtx.r[3], &world->r[3]);
        Params_Construct(&params);
        alpha = self->u.b.blendAlpha;
        params.u.w.lights = self->lights;
        params.u.b.blendAlpha = alpha;
        params.u.b.hiLite = self->obj.bits >> 41;
        params.u.b.sortLayer = self->u.b.sortLayer;
        {
            params.u.bits = ((((((((params.u.bits & ~(1UL << 56)) | ((u64)((self->obj.bits >> 33) & 1) << 56)) & ~(1UL << 57)) | ((u64)GetFogGroup(self) << 57)) & ~(1UL << 59)) | ((u64)GetShadowEnable(self) << 59)) & ~(7UL << 60)) | ((u64)(clip & 7) << 60));
        }
        {
            ApeRGBA color = self->u.b.color;

            params.color = color;
        }
        params.meshVisMask = self->meshVisMask;
        skeleton = self->vtbl->getSkeleton((char *)self + self->vtbl->skeletonDelta);
        if (skeleton)
            {
            unsigned int count = skeleton->boneCount;

            AddBones__23AglTopologyRenderParamsPC4AMtxUi(&params, GetBoneMtxArray__11ApeSkeleton(skeleton), count);
        }
        if (def->vtbl->render((char *)def + def->vtbl->renderDelta, &params)) {
            self->renderedTime = self->visitTime;
            if (self->parent) {
                ApeInstance *root = GetRoot__6ApeObj(self);

                root->vtbl->setRendered((char *)root + root->vtbl->renderedDelta, self->visitTime);
            }
        }
        if (self->callback) {
            ApeInstanceCBData data;

            data.params = &params;
            data.user = self->callbackUser;
            data.kind = 0;
            self->callback(self, &data);
        }
    }
    ProcessDebugFlags__C6ApeObj(self);
}
