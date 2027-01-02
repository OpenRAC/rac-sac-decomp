/* SCRNINVENTORY_RenderMoby__Fv -- 2912 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the geometry of the current item on the inventory screen: every item has its own offset, angles
 * and size, turns slowly around the upright axis and stands in front of the camera at a fixed point of
 * the screen. The colour in use is saved and put back; one item gets a colour of its own. When the near
 * depth of the camera is not 1, the function sets it to 1 and stops there, without the colour being put
 * back.
 *
 * The retail frame has room for one more matrix that nothing uses; it is declared here as `unused`. As in
 * the retail code, nothing is done for the three last items, the answer of GADGET_IsTransformed is not
 * used, the offset and the angles are cleared twice on the first call, the last rows of one identity copy,
 * of the view matrix and of the product are replaced unread, some vector results are stored on the stack
 * and never read back, and the position, the size and the two zero vectors are copied with a fourth
 * component that is never set.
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

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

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

/* The bool a comparison builds up: a single byte. */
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

static __inline__ void SetScale(ApeObj *self, const PVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const PMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* The product of EeVuMulFloat in the other sources, with the bits of the factor in an int: the registers
   of the retail code show it. */
static __inline__ vfreg EeVuMulFloatI(vfreg a, float s)
{
    int t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef struct ScreenPoint { float x, y; } ScreenPoint;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;                     /* 0x5C */
} GadgetData;

typedef struct InventoryState {
    int mode;                               /* 0x00 */
    char pad_04[4];
    int cursorColumn;                       /* 0x08 */
    int cursorRow;                          /* 0x0C */
    char pad_10[8];
    unsigned int item;                      /* 0x18 */
    char pad_1C[0x60];
    unsigned int *items;                    /* 0x7C */
    int enabled;                            /* 0x80 */
    int forced;                             /* 0x84 */
    int active;                             /* 0x88 */
} InventoryState;

typedef struct DrawObjManager {
    char pad_00[0x2CB24];
    ApeObj *itemInst;                       /* 0x2CB24 */
    char pad_2CB28[0xC];
    int hackMode;                           /* 0x2CB34 */
} DrawObjManager;

typedef struct RenderCamera {
    char pad_00[0x100];
    PMtx view;                              /* 0x100 */
    char pad_140[0x20];
    PVec3 forward;                          /* 0x160 */
} RenderCamera;

typedef struct McpGlobals {
    char pad_00[0x1C094];
    RenderCamera *camera;                   /* 0x1C094 */
} McpGlobals;

typedef struct Ape {
    int unk_00;
    float frameTime;                        /* 0x04 */
} Ape;

extern InventoryState D_L01_003AA0B8;
extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern McpGlobals *g_pMcpGlobals;
extern unsigned int g_CurrentDynamicColor;
extern PVec3 _10AVec3Const$ZERO;
extern PMtx _9AMtxConst$IDENTITY;
extern PVec3 D_L01_003299B0;
extern int D_L01_003299C0;
extern PVec3 D_L01_003299D0;
extern int D_L01_003299E0;
extern ScreenPoint D_L01_003299E8;
extern int D_L01_003299F0;
extern PVec3 D_L01_00329A00;
extern int D_L01_00329A10;
extern float D_L01_00267324;
extern float D_L01_00267328;
extern float D_L01_0026732C;
extern float D_L01_00267330;
extern void SCRNINVENTORY_ReleaseItemGeoInst__Fv(void);
extern void SCRNINVENTORY_InitItemGeoInst__Fv(void);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int gadget, int level);
extern float CAMERA_GetNearDepth__Fv(void);
extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern void UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(RenderCamera *self, PVec3 *out, const ScreenPoint *point);
extern Ape *Inst__3Ape(void);
extern PMtx *CreateXRot__4AMtxf(PMtx *self, float angle);
extern PMtx *CreateYRot__4AMtxf(PMtx *self, float angle);
extern PMtx *CreateZRot__4AMtxf(PMtx *self, float angle);
extern PMtx *Mul__4AMtxRC4AMtx(PMtx *self, const PMtx *other);
extern PMtx *PreMul__4AMtxRC4AMtx(PMtx *self, const PMtx *other);
extern PMtx *Mul__4AMtxRC4AMtxT1(PMtx *self, const PMtx *a, const PMtx *b);
extern PMtx *Transpose__4AMtx(PMtx *self);

static __inline__ float Remainder(float a, float b)
{
    float turns = a / b;

    turns = (float)(int)turns;
    return a - turns * b;
}

/* Brings an angle back between minus pi and pi. */
static __inline__ float WrapAngle(float a)
{
    float half = a >= 0.0f ? 3.1415927f : -3.1415927f;

    a += half;
    a = Remainder(a, 6.2831855f);
    return a - half;
}

static __inline__ void Reset(PVec3 *out)
{
    PVec3 zero;

    SetVector(&zero, 0.0f, 0.0f, 0.0f);
    out->q = zero.q;
}

static __inline__ void SetOpposite(PVec3 *out, const PVec3 *a)
{
    PVec3 result;

    EeVuStore(&result, EeVuNeg(EeVuLoad(a)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void SetProduct(PVec3 *out, const PVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloatI(EeVuLoad(a), scale));
}

static __inline__ void SetObjectScale(ApeObj *object, float size)
{
    PVec3 scale;

    SetVector(&scale, size, size, size);
    SetScale(object, &scale);
}

/* True when the inventory is in the given mode. */
static __inline__ Bool IsMode(int mode)
{
    Bool result;

    result.value = 0;
    if (D_L01_003AA0B8.mode == mode) {
        result.value = 1;
    }
    return result;
}

void SCRNINVENTORY_RenderMoby__Fv(void)
{
    unsigned short mask;
    unsigned int color;

    if (D_L01_003AA0B8.active == 0 || (D_L01_003AA0B8.enabled == 0 && D_L01_003AA0B8.forced == 0)) {
        SCRNINVENTORY_ReleaseItemGeoInst__Fv();
        return;
    }
    if (!IsMode(1).value) {
        SCRNINVENTORY_ReleaseItemGeoInst__Fv();
        return;
    }
    SCRNINVENTORY_InitItemGeoInst__Fv();
    _14DrawObjManager$s_singletonInstance->hackMode = 1;
    GADGET_IsTransformed__FUi(D_L01_003AA0B8.items[D_L01_003AA0B8.cursorRow * 6 + D_L01_003AA0B8.cursorColumn]);
    mask = 0;
    WEAPON_GetGroupMask__FRUsUii(&mask, D_L01_003AA0B8.item, GADGET_GetData__FUi(D_L01_003AA0B8.item)->level);
    if (D_L01_003AA0B8.item == 7) {
        mask = 0xFFFE;
    }
    if (D_L01_003299C0 == 0) {
        D_L01_003299C0 = 1;
        SetVector(&D_L01_003299B0, 0.0f, 0.0f, 0.0f);
    }
    if (D_L01_003299E0 == 0) {
        D_L01_003299E0 = 1;
        SetVector(&D_L01_003299D0, 0.0f, 0.0f, 0.0f);
    }
    Reset(&D_L01_003299B0);
    D_L01_00267324 = 1.0f;
    Reset(&D_L01_003299D0);
    if (D_L01_003AA0B8.item == 0xF) {
        D_L01_003299D0.v.x = -90.0f;
    } else if (D_L01_003AA0B8.item == 0x12) {
        D_L01_003299B0.v.x = -0.02f;
        D_L01_003299B0.v.y = -0.04f;
        D_L01_003299D0.v.x = 90.0f;
        D_L01_003299D0.v.z = 180.0f;
        D_L01_00267324 = 0.9f;
    } else if (D_L01_003AA0B8.item == 0x21) {
        D_L01_003299D0.v.z = 90.0f;
    } else if (D_L01_003AA0B8.item == 0x18) {
        D_L01_003299B0.v.x = -0.005f;
        D_L01_003299B0.v.y = 0.15f;
        D_L01_00267324 = 1.5f;
    } else if (D_L01_003AA0B8.item == 0x11) {
        D_L01_00267324 = 0.5f;
        D_L01_003299D0.v.x = 270.0f;
    } else if (D_L01_003AA0B8.item == 0xC) {
        D_L01_00267324 = 0.5f;
        D_L01_003299B0.v.y = -0.05f;
    } else if (D_L01_003AA0B8.item == 0xD) {
        D_L01_00267324 = 3.0f;
        D_L01_003299B0.v.y = -0.05f;
    } else if (D_L01_003AA0B8.item == 0x10) {
        D_L01_00267324 = 0.3f;

        D_L01_003299B0.v.y = -0.05f;
        D_L01_003299D0.v.z = 60.0f;
    } else if (D_L01_003AA0B8.item == 0xE) {
        D_L01_00267324 = 1.5f;
        D_L01_003299B0.v.y = 0.15f;
    } else if (D_L01_003AA0B8.item == 0x22) {
        D_L01_00267324 = 0.23f;
        D_L01_003299B0.v.x = 0.02f;
    } else if (D_L01_003AA0B8.item == 0x23) {
        D_L01_00267324 = 0.25f;
        D_L01_003299D0.v.z = 90.0f;
    } else if (D_L01_003AA0B8.item == 0x19) {
        D_L01_00267324 = 1.5f;
        D_L01_003299D0.v.x = 90.0f;
        D_L01_003299D0.v.z = 180.0f;
        D_L01_003299B0.v.y = 0.02f;
    } else if (D_L01_003AA0B8.item == 0x1A || D_L01_003AA0B8.item == 0x17) {
        D_L01_00267324 = 0.5f;

        D_L01_003299D0.v.z = 90.0f;
        D_L01_003299B0.v.x = -0.04f;
    } else if (D_L01_003AA0B8.item == 0x25 || D_L01_003AA0B8.item == 0x26 || D_L01_003AA0B8.item == 0x27) {
    } else if (D_L01_003AA0B8.item == 0x20) {
        D_L01_00267324 = 0.5f;
        D_L01_003299B0.v.y = -0.05f;
    } else if (D_L01_003AA0B8.item == 3) {
        D_L01_00267324 = 0.2f;

        D_L01_003299D0.v.z = 90.0f;
        D_L01_003299B0.v.y = -0.02f;
        D_L01_003299B0.v.x = 0.02f;
    } else if (D_L01_003AA0B8.item == 6) {
        D_L01_00267324 = 0.4f;
        D_L01_003299D0.v.x = 5.0f;
        D_L01_003299D0.v.z = 90.0f;
    } else if (D_L01_003AA0B8.item == 9) {
        D_L01_00267324 = 0.2f;
        D_L01_003299B0.v.x = -0.01f;
    } else if (D_L01_003AA0B8.item == 4) {
        D_L01_00267324 = 0.25f;
        D_L01_003299D0.v.x = 270.0f;
    } else if (D_L01_003AA0B8.item == 8) {
        D_L01_00267324 = 0.25f;
        D_L01_003299D0.v.z = 90.0f;
    } else if (D_L01_003AA0B8.item == 5) {
        D_L01_003299D0.v.z = 90.0f;
        D_L01_00267324 = 0.2f;
        D_L01_003299B0.v.y = -0.03f;
    } else if (D_L01_003AA0B8.item == 7) {
        D_L01_00267324 = 0.5f;
        D_L01_003299B0.v.y = 0.05f;
    } else if (D_L01_003AA0B8.item == 0xA) {
        D_L01_00267324 = 0.2f;
        D_L01_003299D0.v.z = 90.0f;
    } else if (D_L01_003AA0B8.item == 2) {
        D_L01_00267324 = 0.25f;
        D_L01_003299D0.v.z = 90.0f;
    } else if (D_L01_003AA0B8.item == 0x1B) {
        D_L01_00267324 = 0.3f;
    }
    color = g_CurrentDynamicColor;
    if (D_L01_003AA0B8.item == 0x10) {
        g_CurrentDynamicColor = 0xFFFF8989;
    }
    if (_14DrawObjManager$s_singletonInstance->itemInst != 0) {
        PVec3 position;
        PMtx world;
        PMtx unused;
        PMtx turn;

        if (CAMERA_GetNearDepth__Fv() != 1.0f) {
            CAMERA_SetNearFarDepth__Fff(1.0f, CAMERA_GetFarDepth__Fv());
            return;
        }
        if (D_L01_003299F0 == 0) {
            D_L01_003299F0 = 1;
            D_L01_003299E8.x = 0.92f;
            D_L01_003299E8.y = 0.55f;
        }
        UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(g_pMcpGlobals->camera, &position, &D_L01_003299E8);
        world.row[0].q = _9AMtxConst$IDENTITY.row[0].q;
        world.row[1].q = _9AMtxConst$IDENTITY.row[1].q;
        world.row[2].q = _9AMtxConst$IDENTITY.row[2].q;
        world.row[3].q = position.q;
        D_L01_00267328 += Inst__3Ape()->frameTime * D_L01_0026732C;
        CreateXRot__4AMtxf(&turn, WrapAngle(D_L01_003299D0.v.x * 0.017453292f));
        {
            PMtx other;

            CreateZRot__4AMtxf(&other, WrapAngle(D_L01_003299D0.v.z * 0.017453292f));
            Mul__4AMtxRC4AMtx(&turn, &other);
            CreateYRot__4AMtxf(&other, WrapAngle(D_L01_00267328 * 0.017453292f));
            Mul__4AMtxRC4AMtx(&turn, &other);
        }
        if (D_L01_00329A10 == 0) {
            SetVector(&D_L01_00329A00, 0.0f, 0.0f, 0.0f);
            D_L01_00329A10 = 1;
        }
        {
            PMtx away;
            PMtx back;

            CopyMatrix(&away, &_9AMtxConst$IDENTITY);
            CopyMatrix(&back, &_9AMtxConst$IDENTITY);
            EeVuStore(&back.row[3], EeVuLoad(&D_L01_00329A00));
            SetOpposite(&away.row[3], &D_L01_00329A00);
            PreMul__4AMtxRC4AMtx(&world, &back);
            PreMul__4AMtxRC4AMtx(&world, &turn);
            PreMul__4AMtxRC4AMtx(&world, &away);
        }
        {
            PVec3 back;

            SetProduct(&back, &g_pMcpGlobals->camera->forward, -D_L01_00267330);
            {
                PVec3 sum;
                PVec3 first;

                EeVuStore(&first, EeVuAdd(EeVuLoad(&world.row[3]), EeVuLoad(&back)));
                EeVuStore(&sum, EeVuAdd(EeVuLoad(&first), EeVuLoad(&D_L01_003299B0)));
                EeVuStore(&world.row[3], EeVuLoad(&sum));
            }
        }
        {
            PMtx copy;
            PMtx view;

            CopyMatrix(&copy, &world);
            {
                const RenderCamera *camera = g_pMcpGlobals->camera;

                view.row[0].q = camera->view.row[0].q;
                view.row[1].q = camera->view.row[1].q;
                view.row[2].q = camera->view.row[2].q;
                view.row[3].q = camera->view.row[3].q;
            }
            Transpose__4AMtx(&view);
            view.row[3].q = _10AVec3Const$ZERO.q;
            Mul__4AMtxRC4AMtxT1(&world, &copy, &view);
            world.row[3].q = copy.row[3].q;
        }
        SetObjectMatrix(_14DrawObjManager$s_singletonInstance->itemInst, &world);
        SetObjectScale(_14DrawObjManager$s_singletonInstance->itemInst, D_L01_00267324);
        _14DrawObjManager$s_singletonInstance->itemInst->lightMask = ~(0xFFFF0000 | mask);
    }
    g_CurrentDynamicColor = color;
}
