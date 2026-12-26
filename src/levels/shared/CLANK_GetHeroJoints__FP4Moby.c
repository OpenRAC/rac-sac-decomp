/* CLANK_GetHeroJoints__FP4Moby -- 3080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the animation of Clank: finishes the pose, draws the glow of his hand when it was asked for,
 * splashes at the feet, keeps the joint positions of the legs, runs the callbacks of the states and
 * effects, and places the carried moby and the hat of the cheat.
 *
 * As in the retail code, the position of the glow is also copied to an aligned vector that is never read,
 * the object of the hat is tested for null twice, and a scale that was just set to one is compared with one.
 * The fourth components of that vector, of the local matrix rows and of the scale are never set; they are
 * copied with the others.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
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

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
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

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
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

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. */
static __inline__ void PlaceObject(ApeObj *self, const MATRIX4 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    } else if (self->def->kind == 0x6B11F90E) {
        SetScale(self, &_10AVec3Const$ONE);
    }
    SetObjectMatrix(self, &matrix);
}

static __inline__ void SetFrom3(AVec3 *out, const VEC3 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

typedef struct Skeleton {
    char pad_00[0x28];
    unsigned long unk_28 : 56;      /* 0x28 */
    unsigned long dirty : 1;
    unsigned long unk_2F : 7;
} Skeleton;

typedef struct VtEntry {
    short delta;
    short index;
    Skeleton *(*fn)(void *self);
} VtEntry;

typedef struct Vtable {
    VtEntry entries[8];
} Vtable;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    char pad_40[8];
    struct MobyVars *vars;          /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x1C];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct Vec2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} Vec2;

typedef struct Clank {
    MATRIX4 mat;                    /* 0x0000 */
    char pad_0040[0x220];
    Moby *moby;                     /* 0x0260 */
    char pad_0264[0x3C];
    float scale;                    /* 0x02A0 */
    char pad_02A4[0x110];
    Moby *carried;                  /* 0x03B4 */
    char pad_03B8[0x1B8];
    char effects[0x208];            /* 0x0570 */
    char leftLeg[0x18C];            /* 0x0778 */
    char rightLeg[0x18C];           /* 0x0904 */
    unsigned char jointsRead;       /* 0x0A90 */
    char pad_0A91[0x23];
    char states[0x28C];             /* 0x0AB4 */
    char upperStates[0x248];        /* 0x0D40 */
    MATRIX4 rideMatrix;             /* 0x0F88 */
    char pad_0FC8[0xC];
    unsigned char rideKind;         /* 0x0FD4 */
    char pad_0FD5[0xB];
    unsigned char leftSplash;       /* 0x0FE0 */
    unsigned char rightSplash;      /* 0x0FE1 */
    char pad_0FE2[0x2E];
    Vec2 glowPhase;                 /* 0x1010 */
    int glowTime;                   /* 0x1018 */
    char pad_101C[0x138];
    char translator[0x9C];          /* 0x1154 */
    int flags;                      /* 0x11F0 */
    char pad_11F4[0xC];
    Moby *hat;                      /* 0x1200 */
} Clank;

typedef struct MobyVars {
    char pad_00[0xB8];
    Clank *clank;                   /* 0xB8 */
} MobyVars;

typedef struct HandleRef { unsigned int value; } HandleRef;
extern HandleRef g_Clank_GlowMat;
extern HandleRef D_L01_0032570C;
extern Vec2 D_L01_003B1878;
extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(void *self, Moby *moby, const MATRIX4 *matrix);
extern void PostAnimCallback__12StateMachineP4Moby(void *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int children);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int scaled, int unit);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int scaled, int unit);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int name, const MATRIX4 *matrix, unsigned char group);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int now);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int texture);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

extern struct DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *position, unsigned int material, float width, float height,
    unsigned int color, int unused, float angle);

extern void CLANK_FootSplash__FP5CLANKUi(Clank *self, unsigned int bone);

extern void IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(void *self, Moby *moby, float weight, const MATRIX4 *matrix,
    float scale);

extern unsigned int CHEAT_IsActive__FUi(unsigned int cheat);

static __inline__ Skeleton *GetSkeleton(ApeObj *object)
{
    Vtable *vtable = object->vtable;

    return vtable->entries[7].fn((char *)object + vtable->entries[7].delta);
}

static __inline__ void SyncBones(Moby *moby)
{
    Dirty__6ApeObj(moby->object);
    GetSkeleton(moby->object)->dirty = 1;
    Sync__6ApeObjbT1(moby->object, 0, 1);
}

static __inline__ void ToVector(AVec3 *out, const VEC3 *in)
{
    AVec3 t;

    SetFrom3(&t, in);
    out->q = t.q;
}

/* Turns a vector by an angle given as its cosine and sine. */
static __inline__ void Rotate(Vec2 *v, const Vec2 *turn)
{
    float x = turn->x * v->x - turn->y * v->y;
    float y = turn->x * v->y + turn->y * v->x;

    v->x = x;
    v->y = y;
}

static __inline__ void Unpack(Color *out, unsigned int color)
{
    out->r = color;
    out->g = color >> 8;
    out->b = color >> 16;
    out->a = color >> 24;
}

static __inline__ void SetTint(Moby *moby, const Color *color)
{
    Color tint = *color;

    moby->object->tint = tint;
}

static __inline__ void UpdateTint(Clank *clank)
{
    Color color;

    Unpack(&color, clank->carried->color);
    SetTint(clank->carried, &color);
}

/* The glow at the hand: its size and color swing while it lasts. */
static __inline__ void DrawGlow(Clank *self, Moby *moby)
{
    VEC3 position;
    AVec3 vector;
    unsigned int color;
    float size;
    int texture;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &position, 0xB, 1, 0);
    ToVector(&vector, &position);
    texture = D_L01_0032570C.value;
    g_Clank_GlowMat.value = DRAW_SetMaterialTexHandle__FUii(g_Clank_GlowMat.value, texture);
    if (self->glowTime > 0) {
        float t;

        Rotate(&self->glowPhase, &D_L01_003B1878);
        t = (self->glowPhase.x + 1.0f) * 0.5f;
        self->glowTime--;
        color = COLOR_Lerp__FUiUif(0xAA0000FF, 0xFF1010FF, t);
        size = t * 0.1f + 0.1f;
    } else {
        color = 0xAA0000FF;
        size = 0.1f;
    }
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&position, g_Clank_GlowMat.value, size, size, color, 0, 0.05f);
}

static __inline__ void ClearFlags(int *flags, int mask)
{
    *flags &= ~mask;
}

void CLANK_GetHeroJoints__FP4Moby(Moby *moby)
{
    Clank *clank = moby->vars->clank;
    const MATRIX4 *matrix;

    matrix = &clank->rideMatrix;
    if (clank->rideKind != 1) {
        matrix = &clank->moby->mat;
    }
    AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(clank->translator, moby, matrix);
    if ((unsigned char)clank->flags & 1) {
        SyncBones(moby);
        DrawGlow(clank, moby);
        ClearFlags(&clank->flags, 1);
    }
    if (clank->leftSplash) {
        CLANK_FootSplash__FP5CLANKUi(clank, 0x35);
        clank->leftSplash = 0;
    } else if (clank->rightSplash) {
        CLANK_FootSplash__FP5CLANKUi(clank, 0x39);
        clank->rightSplash = 0;
    }
    IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(clank->leftLeg, clank->moby, 1.0f, &clank->mat, clank->scale);
    IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(clank->rightLeg, clank->moby, 1.0f, &clank->mat, clank->scale);
    clank->jointsRead = 1;
    PostAnimCallback__12StateMachineP4Moby(clank->states, moby);
    PostAnimCallback__12StateMachineP4Moby(clank->upperStates, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(clank->effects, moby);
    if (clank->carried != 0 && clank->carried->object != 0) {
        PlaceObject(clank->carried->object, &clank->carried->mat);
        UpdateTint(clank);
    }
    if (CHEAT_IsActive__FUi(0xA)) {
        if (clank->hat == 0) {
            clank->hat = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x89FBD188, 0xD76CC9A2, 0, 0);
        }
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(clank->moby, &clank->hat->mat, 4, 1, 0);
        if (clank->hat->object != 0) {
            SetVisible__6ApeObjbT1(clank->hat->object, 1, 0);
            if (clank->hat->object != 0) {
                PlaceObject(clank->hat->object, &clank->hat->mat);
            }
        }
    } else if (clank->hat != 0) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(clank->hat, 1);
        clank->hat = 0;
    }
}
