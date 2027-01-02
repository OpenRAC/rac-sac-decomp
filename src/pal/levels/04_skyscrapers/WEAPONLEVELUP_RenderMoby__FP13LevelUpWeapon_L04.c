/* WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon -- 2604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the weapon of the level-up screen: every weapon has its own place, angles and size in front of the
 * camera, where it turns round and grows to its full size.
 *
 * The retail frame has room for one more matrix that nothing uses; it is declared here as `unused`. As in
 * the retail code, nothing is done for the three last weapons, the data of the gadget are looked up without
 * being used, some sums are stored on the stack and never read back, and the position and the size are
 * copied with a fourth component that is never set. On the first call the place and the angles are set to
 * zero twice, and the last row of the matrix that moves the centre away is copied from the identity and
 * overwritten before it is read.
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

typedef struct LevelUpWeapon {
    char pad_00[0x90];
    unsigned short groupMask;               /* 0x90 */
    char pad_92[2];
    void *anim;                             /* 0x94 */
    char pad_98[0x44];
    unsigned int gadget;                    /* 0xDC */
    char pad_E0[8];
    unsigned char finished;                 /* 0xE8 */
    char pad_E9[3];
    float size;                             /* 0xEC */
    float progress;                         /* 0xF0 */
    float time;                             /* 0xF4 */
} LevelUpWeapon;

typedef struct DrawObjManager {
    char pad_00[0x24B24];
    ApeObj *itemInst;                       /* its place changes with the level */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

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

extern LevelUpWeapon D_L04_0033C140;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern McpGlobals *g_pMcpGlobals;
extern PMtx _9AMtxConst$IDENTITY;
extern PVec3 D_L04_002F6560;
extern int D_L04_002F6570;
extern PVec3 D_L04_002F6580;
extern int D_L04_002F6590;
extern ScreenPoint D_L04_002F6598;
extern int D_L04_002F65A0;
extern PVec3 D_L04_002F65B0;
extern int D_L04_002F65C0;
extern float D_L04_00271CAC;
extern float D_L04_00271CB0;
extern float D_L04_00271CB4;
extern float D_L04_00271CB8;
extern void func_L04_03CE30(void);
extern void func_L04_03CAB0(LevelUpWeapon *weapon);
extern void *GADGET_GetData__FUi(unsigned int gadget);
extern void UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(RenderCamera *self, PVec3 *out, const ScreenPoint *point);
extern Ape *Inst__3Ape(void);
extern PMtx *CreateXRot__4AMtxf(PMtx *self, float angle);
extern PMtx *CreateYRot__4AMtxf(PMtx *self, float angle);
extern PMtx *CreateZRot__4AMtxf(PMtx *self, float angle);
extern PMtx *Mul__4AMtxRC4AMtx(PMtx *self, const PMtx *other);
extern PMtx *PreMul__4AMtxRC4AMtx(PMtx *self, const PMtx *other);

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

static __inline__ float Lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}

static __inline__ void SetMask(unsigned int *out, const LevelUpWeapon *self)
{
    if (D_L04_0033C140.gadget == 7)
        *out = 0xFFFE;
    else
        *out = self->groupMask;
}

void WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon(LevelUpWeapon *self)
{
    unsigned int item;
    unsigned int mask;

    if (D_L04_0033C140.finished)
        return;
    if (self->anim == 0) {
        func_L04_03CE30();
        return;
    }
    func_L04_03CAB0(self);
    item = self->gadget;
    GADGET_GetData__FUi(item);
    SetMask(&mask, self);
    if (D_L04_002F6570 == 0) {
        SetVector(&D_L04_002F6560, 0.0f, 0.0f, 0.0f);
        D_L04_002F6570 = 1;
    }
    if (D_L04_002F6590 == 0) {
        SetVector(&D_L04_002F6580, 0.0f, 0.0f, 0.0f);
        D_L04_002F6590 = 1;
    }
    Reset(&D_L04_002F6560);
    D_L04_00271CB0 = 1.0f;
    Reset(&D_L04_002F6580);
    if (item == 0xF) {
        D_L04_002F6580.v.x = -90.0f;
    } else if (item == 0x12) {
        D_L04_002F6560.v.x = -0.02f;
        D_L04_002F6560.v.y = -0.04f;
        D_L04_002F6580.v.x = 90.0f;
        D_L04_002F6580.v.z = 180.0f;
        D_L04_00271CB0 = 0.9f;
    } else if (item == 0x21) {
        D_L04_002F6580.v.z = 90.0f;
    } else if (item == 0x18) {
        D_L04_002F6560.v.x = -0.005f;
        D_L04_002F6560.v.y = 0.15f;
        D_L04_00271CB0 = 1.5f;
    } else if (item == 0x11) {
        D_L04_00271CB0 = 0.5f;
        D_L04_002F6580.v.x = 270.0f;
    } else if (item == 0xC) {
        D_L04_00271CB0 = 0.5f;
        D_L04_002F6560.v.y = -0.05f;
    } else if (item == 0xD) {
        D_L04_00271CB0 = 3.0f;
        D_L04_002F6560.v.y = -0.05f;
    } else if (item == 0x10) {
        D_L04_00271CB0 = 0.3f;
        D_L04_002F6560.v.y = -0.05f;
        D_L04_002F6580.v.z = 60.0f;
    } else if (item == 0xE) {
        D_L04_00271CB0 = 1.5f;
        D_L04_002F6560.v.y = 0.15f;
    } else if (item == 0x22) {
        D_L04_00271CB0 = 0.23f;
        D_L04_002F6560.v.x = 0.02f;
    } else if (item == 0x23) {
        D_L04_00271CB0 = 0.25f;
        D_L04_002F6580.v.z = 90.0f;
    } else if (item == 0x19) {
        D_L04_00271CB0 = 1.5f;
        D_L04_002F6580.v.x = 90.0f;
        D_L04_002F6580.v.z = 180.0f;
        D_L04_002F6560.v.y = 0.02f;
    } else if (item == 0x1A) {
        D_L04_00271CB0 = 0.5f;
        D_L04_002F6580.v.z = 90.0f;
        D_L04_002F6560.v.x = -0.04f;
    } else if (item == 0x25 || item == 0x26 || item == 0x27) {
    } else if (item == 0x20) {
        D_L04_00271CB0 = 0.5f;
        D_L04_002F6560.v.y = -0.05f;
    } else if (item == 3) {
        D_L04_00271CB0 = 0.2f;
        D_L04_002F6580.v.z = 90.0f;
        D_L04_002F6560.v.y = -0.02f;
        D_L04_002F6560.v.x = 0.02f;
    } else if (item == 6) {
        D_L04_00271CB0 = 0.4f;
        D_L04_002F6580.v.x = 5.0f;
        D_L04_002F6580.v.z = 90.0f;
    } else if (item == 9) {
        D_L04_00271CB0 = 0.2f;
        D_L04_002F6560.v.x = -0.01f;
    } else if (item == 4) {
        D_L04_00271CB0 = 0.25f;
        D_L04_002F6580.v.x = 270.0f;
    } else if (item == 8) {
        D_L04_00271CB0 = 0.25f;
        D_L04_002F6580.v.z = 90.0f;
    } else if (item == 5) {
        D_L04_002F6580.v.z = 90.0f;
        D_L04_00271CB0 = 0.2f;
        D_L04_002F6560.v.y = -0.03f;
    } else if (item == 7) {
        D_L04_00271CB0 = 0.5f;
        D_L04_002F6560.v.y = 0.05f;
    } else if (item == 0xA) {
        D_L04_00271CB0 = 0.2f;
        D_L04_002F6580.v.z = 90.0f;
    } else if (item == 2) {
        D_L04_00271CB0 = 0.25f;
        D_L04_002F6580.v.z = 90.0f;
    }
    if (_14DrawObjManager$s_singletonInstance.instance->itemInst != 0) {
        PVec3 position;
        PMtx world;
        PMtx unused;
        PMtx turn;

        if (D_L04_002F65A0 == 0) {
            D_L04_002F6598.x = 0.5f;
            D_L04_002F6598.y = 0.5f;
            D_L04_002F65A0 = 1;
        }
        UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(g_pMcpGlobals->camera, &position, &D_L04_002F6598);
        world.row[0].q = _9AMtxConst$IDENTITY.row[0].q;
        world.row[1].q = _9AMtxConst$IDENTITY.row[1].q;
        world.row[2].q = _9AMtxConst$IDENTITY.row[2].q;
        world.row[3].q = position.q;
        D_L04_00271CB4 += Inst__3Ape()->frameTime * D_L04_00271CB8;
        CreateXRot__4AMtxf(&turn, WrapAngle(D_L04_002F6580.v.x * 0.017453292f));
        {
            PMtx other;

            CreateZRot__4AMtxf(&other, WrapAngle(D_L04_002F6580.v.z * 0.017453292f));
            Mul__4AMtxRC4AMtx(&turn, &other);
            CreateYRot__4AMtxf(&other, WrapAngle(D_L04_00271CB4 * 0.017453292f));
            Mul__4AMtxRC4AMtx(&turn, &other);
        }
        if (D_L04_002F65C0 == 0) {
            D_L04_002F65C0 = 1;
            SetVector(&D_L04_002F65B0, 0.0f, 0.0f, 0.0f);
        }
        {
            PMtx away;
            PMtx back;

            CopyMatrix(&away, &_9AMtxConst$IDENTITY);
            CopyMatrix(&back, &_9AMtxConst$IDENTITY);
            EeVuStore(&back.row[3], EeVuLoad(&D_L04_002F65B0));
            SetOpposite(&away.row[3], &D_L04_002F65B0);
            PreMul__4AMtxRC4AMtx(&world, &back);
            PreMul__4AMtxRC4AMtx(&world, &turn);
            PreMul__4AMtxRC4AMtx(&world, &away);
        }
        {
            PVec3 back;

            SetProduct(&back, &g_pMcpGlobals->camera->forward, -0.5f);
            {
                PVec3 sum;
                PVec3 first;

                EeVuStore(&first, EeVuAdd(EeVuLoad(&world.row[3]), EeVuLoad(&back)));
                EeVuStore(&sum, EeVuAdd(EeVuLoad(&first), EeVuLoad(&D_L04_002F6560)));
                EeVuStore(&world.row[3], EeVuLoad(&sum));
            }
        }
        SetObjectMatrix(_14DrawObjManager$s_singletonInstance.instance->itemInst, &world);
        D_L04_0033C140.progress = D_L04_0033C140.time / (D_L04_00271CAC * 0.5f);
        if (D_L04_0033C140.progress > 1.0f)
            D_L04_0033C140.progress = 1.0f;
        D_L04_0033C140.size = Lerp(0.0f, D_L04_00271CB0, D_L04_0033C140.progress);
        SetObjectScale(_14DrawObjManager$s_singletonInstance.instance->itemInst, D_L04_0033C140.size);
        _14DrawObjManager$s_singletonInstance.instance->itemInst->lightMask = ~(0xFFFF0000 | mask);
    }
}
