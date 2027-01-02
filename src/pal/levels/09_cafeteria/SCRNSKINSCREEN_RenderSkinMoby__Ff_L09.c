/* SCRNSKINSCREEN_RenderSkinMoby__Ff -- 1516 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares the hero in the current skin for drawing on the skin screen. The light mask and the size
 * depend on the form of the display model, and for the first form one channel of its colour goes up and
 * down. The model is turned by the given angle and placed at a fixed point of the screen. When the near
 * depth of the camera is not 1, the function sets it to 1 and stops before it places the model.
 *
 * As in the retail code, the axes of the world matrix are first set to the identity and then overwritten
 * by the rotation before anything reads them. The last row of the camera's view matrix is copied to the
 * stack and then replaced by zero unread, and the last row of the product is replaced by the position
 * unread. The vectors of the last move are stored on the stack but never read back. The position and the
 * size are copied with their fourth component, which is never set.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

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

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

typedef struct PMtx {
    PVec3 row[4];                   /* 0x00 */
} PMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    PMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    PVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const PVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ void SetVector(PVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void CopyMatrix(PMtx *out, const PMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const PVec3 *a, const PVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetObjectMatrix(ApeObj *self, const PMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* A vector times a float. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef struct ScreenPoint { float x, y; } ScreenPoint;
typedef struct DrawVert { PVec3 pos; PVec3 rest; } DrawVert;

typedef struct DrawObjManager {
    int tex[2];                     /* 0x00 */
    char obj3D[0x200][0x24];
    char obj2D[0x320][0x24];
    PMtx mtx[0x200];
    char materials[0x1C];
    short counts[4];
    DrawVert vert[0x1800];
    char unk_00[0x58];              /* +0x00 */
    char unk_58[0x354];             /* +0x58: the state of the effects pass */
    int fontTex[2];                 /* +0x3AC */
    char unk_3B4[0x94];             /* +0x3B4 */
    ApeObj *itemInst;               /* +0x448 */
    char unk_44C[0xC];              /* +0x44C */
    int hackMode;                   /* +0x458 */
} DrawObjManager;

typedef struct RenderCamera {
    char pad_00[0x100];
    PMtx view;                      /* 0x100 */
    char pad_140[0x20];
    PVec3 forward;                  /* 0x160 */
} RenderCamera;

typedef struct McpGlobals {
    char pad_00[0x1C094];
    RenderCamera *camera;           /* 0x1C094 */
} McpGlobals;

typedef struct Ape {
    int unk_00;
    float frameTime;                /* 0x04 */
} Ape;

typedef struct UpdateSlot {
    short delta;                    /* 0x00 */
    short index;
    void (*call)(void *self, float dt); /* 0x04 */
} UpdateSlot;

typedef struct UpdateVtbl {
    char pad_00[0x38];
    UpdateSlot update;              /* 0x38 */
} UpdateVtbl;

typedef struct Compositor {
    char pad_00[0x24];
    UpdateVtbl *vtbl;               /* 0x24 */
} Compositor;

typedef struct Moby {
    char pad_00[0x50];
    void *matrices;                 /* 0x50 */
    char pad_54[0x18];
    unsigned int color;             /* 0x6C */
    float colorTime;                /* 0x70 */
    unsigned short lightMask;       /* 0x74 */
} Moby;

extern unsigned char D_L09_0028C860;
extern int D_L09_0028C830;
extern int D_L09_0028C84C;
extern Compositor *D_L09_0028C864;
extern int D_L09_0028C848;
extern Moby *D_L09_0028C85C;
extern float D_L09_0028C8C4;
extern float D_L09_0028C8C8;
extern int D_L09_0028C83C;
extern ScreenPoint D_L09_00352398;
extern int D_L09_003523A0;
extern void *g_pMobyForm;
extern char g_pPackedMatrices[];
extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern McpGlobals *g_pMcpGlobals;
extern PVec3 _10AVec3Const$ZERO;
extern PMtx _9AMtxConst$IDENTITY;
extern void SCRNSKINSCREEN_InitItemGeoInst__F12SPHeroSkinId(int skin);
extern int HUDDIAG_IsShowing__Fv(void);
extern float CAMERA_GetNearDepth__Fv(void);
extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern void UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(RenderCamera *self, PVec3 *out, const ScreenPoint *point);
extern Ape *Inst__3Ape(void);
extern PMtx *CreateYRot__4AMtxf(PMtx *self, float angle);
extern PMtx *Mul__4AMtxRC4AMtxT1(PMtx *self, const PMtx *a, const PMtx *b);
extern PMtx *Transpose__4AMtx(PMtx *self);

static __inline__ float Remainder(float a, float b)
{
    float turns = a / b;

    turns = (float)(int)turns * b;
    return a - turns;
}

/* Brings an angle back between minus pi and pi. */
static __inline__ float WrapAngle(float a)
{
    float half = a >= 0.0f ? 3.1415927f : -3.1415927f;

    a += half;
    a = Remainder(a, 6.2831855f);
    return a - half;
}

static __inline__ void SetProduct(PVec3 *out, const PVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

/* The brightness of one colour channel goes up and down in two seconds. */
static __inline__ void PulseColor(unsigned int *color, float *time, int channel, float step)
{
    float level;
    int shift = channel * 8;

    if (*time < 1.0f)
        level = *time;
    else
        level = 2.0f - *time;
    *color = (int)(level * 88.0f + 112.0f) << shift | 0xFF000000;
    *time += step;
    if (*time >= 2.0f)
        *time -= 2.0f;
}

static __inline__ void SetSize(ApeObj *self, const PVec3 *scale)
{
    int scaled = 0;

    self->scale.q = scale->q;
    if (!IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value)
        scaled = 1;
    self->hasScale = scaled;
    Dirty__6ApeObj(self);
}

static __inline__ void MoveBy(PVec3 *self, const PVec3 *step)
{
    PVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(self), EeVuLoad(step)));
    EeVuStore(self, EeVuLoad(&result));
}

static __inline__ void SetObjectScale(ApeObj *object, float size)
{
    PVec3 scale;

    SetVector(&scale, size, size, size);
    SetSize(object, &scale);
}

static __inline__ void UpdateCompositor(Compositor *self)
{
    UpdateSlot *slot = &self->vtbl->update;

    slot->call((char *)self + slot->delta, Inst__3Ape()->frameTime);
}

void SCRNSKINSCREEN_RenderSkinMoby__Ff(float angle)
{
    PMtx world;
    PMtx turn;
    PVec3 position;
    PMtx copy;

    if (D_L09_0028C860 == 0 || D_L09_0028C830 == 1 || g_pMobyForm == 0)
        return;
    SCRNSKINSCREEN_InitItemGeoInst__F12SPHeroSkinId(D_L09_0028C84C);
    if (_14DrawObjManager$s_singletonInstance->itemInst == 0)
        return;
    if (D_L09_0028C864 != 0)
        UpdateCompositor(D_L09_0028C864);
    if (D_L09_003523A0 == 0) {
        D_L09_003523A0 = 1;
        D_L09_00352398.x = 0.86f;
        D_L09_00352398.y = 0.9f;
    }
    if (D_L09_0028C848 == 0) {
        PulseColor(&D_L09_0028C85C->color, &D_L09_0028C85C->colorTime, D_L09_0028C84C != 13, 1.0f / 25.0f);
        D_L09_0028C85C->lightMask = 0x20;
        D_L09_0028C8C4 = 0.5f;
    } else if (D_L09_0028C848 == 2) {
        D_L09_0028C85C->lightMask = 0xFFFE;
        D_L09_0028C8C4 = 0.13f;
    } else if (D_L09_0028C848 == 1) {
        D_L09_0028C85C->lightMask = 0;
        D_L09_0028C8C4 = 0.25f;
    } else if (D_L09_0028C848 == 3) {
        D_L09_0028C85C->lightMask = 0;
        D_L09_0028C8C4 = 0.11f;
    }
    D_L09_0028C85C->matrices = g_pPackedMatrices;
    if (CAMERA_GetNearDepth__Fv() != 1.0f) {
        CAMERA_SetNearFarDepth__Fff(1.0f, CAMERA_GetFarDepth__Fv());
        return;
    }
    UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(g_pMcpGlobals->camera, &position, &D_L09_00352398);
    world.row[0].q = _9AMtxConst$IDENTITY.row[0].q;
    world.row[1].q = _9AMtxConst$IDENTITY.row[1].q;
    world.row[2].q = _9AMtxConst$IDENTITY.row[2].q;
    world.row[3].q = position.q;
    CreateYRot__4AMtxf(&turn, WrapAngle(angle));
    world.row[0].q = turn.row[0].q;
    world.row[1].q = turn.row[1].q;
    world.row[2].q = turn.row[2].q;
    CopyMatrix(&copy, &world);
    /* Turns the model with the camera: the transposed axes of its view matrix. */
    {
        const RenderCamera *camera = g_pMcpGlobals->camera;

        {
            PMtx view;

            view.row[0].q = camera->view.row[0].q;
            view.row[1].q = camera->view.row[1].q;
            view.row[2].q = camera->view.row[2].q;
            view.row[3].q = camera->view.row[3].q;
            Transpose__4AMtx(&view);
            view.row[3].q = _10AVec3Const$ZERO.q;
            Mul__4AMtxRC4AMtxT1(&world, &copy, &view);
        }
    }
    world.row[3].q = copy.row[3].q;
    {
        PVec3 back;

        SetProduct(&back, &g_pMcpGlobals->camera->forward, -D_L09_0028C8C8);
        MoveBy(&world.row[3], &back);
    }
    SetObjectMatrix(_14DrawObjManager$s_singletonInstance->itemInst, &world);
    SetObjectScale(_14DrawObjManager$s_singletonInstance->itemInst, D_L09_0028C8C4);
    if (HUDDIAG_IsShowing__Fv() || D_L09_0028C83C == 1)
        _14DrawObjManager$s_singletonInstance->hackMode = 2;
    else
        _14DrawObjManager$s_singletonInstance->hackMode = 1;
    {
        unsigned int mask = D_L09_0028C85C->lightMask;

        _14DrawObjManager$s_singletonInstance->itemInst->lightMask = ~(0xFFFF0000 | mask);
    }
}
