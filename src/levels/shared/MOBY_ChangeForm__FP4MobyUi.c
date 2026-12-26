/* MOBY_ChangeForm__FP4MobyUi -- 1556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the form of a moby: throws away its animation and its object, finds the form with
 * the given id in its type, and creates the object and the animation of that form.
 * Returns whether the type has such a form.
 * As in the retail code, the rows of the matrix and the scale are copied whole, with fourth
 * components that were never set.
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

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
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

typedef struct VtEntry {
    short delta;
    short index;
    void (*fn)();
} VtEntry;

typedef struct Vtable {
    VtEntry entries[8];
} Vtable;

typedef struct ApeAnimCompositor {
    char pad_00[0x24];
    Vtable *vtable;                 /* 0x24 */
} ApeAnimCompositor;

typedef struct ANIM_Mixer {
    ApeAnimCompositor *compositor;  /* 0x00 */
    char pad_04[0xC8];
    void *animations;               /* 0xCC */
} ANIM_Mixer;

typedef struct MobyForm {
    int unk_00;                     /* 0x00 */
    int geom;                       /* 0x04 */
    char pad_08[0x18];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;                     /* 0x00 */
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char formCount;        /* 0x48 */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    ANIM_Mixer *mixer;              /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x14];
    int flags;                      /* 0x64 */
} Moby;

typedef struct McpGlobals {
    char pad_00[0x1C09C];
    void **worlds;                  /* 0x1C09C */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;
extern McpGlobalsRef g_pMcpGlobals;
extern ApeObj *Create__18ApeGeomInstanceMgrP10ApeGeomDef(int def);
extern void RegisterResource__8ApeWorldP10ApeBaseObj(void *world, ApeObj *object);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recursive);
extern void MOBY_InitializeAnimSet__FP4MobyP19GDE_AnimationHeader(Moby *moby, void *header);
extern ApeAnimCompositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(ApeObj *object, unsigned int channels);

int MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int id)
{
    MobyType *type;

    if (moby->mixer != 0 && moby->mixer->compositor != 0) {
        ApeAnimCompositor *compositor = moby->mixer->compositor;

        compositor->vtable->entries[2].fn((char *)compositor + compositor->vtable->entries[2].delta, 3);
        moby->mixer->compositor = 0;
    }
    if (moby->object != 0) {
        ApeObj *object = moby->object;

        ((Vtable *)object->vtable)->entries[2].fn((char *)object + ((Vtable *)object->vtable)->entries[2].delta);
        moby->object = 0;
    }
    type = moby->type;
    if (type->formCount != 0) {
        MobyForm *forms = type->forms;
        unsigned int count = type->formCount;
        unsigned int i;

        for (i = 0; i < count; i++) {
            if (forms[i].id == id) {
                int geom;

                moby->form = i;
                geom = forms[i].geom;
                if (geom != 0) {
                    if (geom != -1) {
                        moby->object = Create__18ApeGeomInstanceMgrP10ApeGeomDef(geom);
                        RegisterResource__8ApeWorldP10ApeBaseObj(*g_pMcpGlobals.instance->worlds, moby->object);
                        if (moby->object != 0) {
                            PlaceObject(moby->object, &moby->mat);
                        }
                        SetVisible__6ApeObjbT1(moby->object, !(moby->flags & 0x20), 0);
                        if (moby->mixer != 0) {
                            MOBY_InitializeAnimSet__FP4MobyP19GDE_AnimationHeader(moby, moby->mixer->animations);
                            if (moby->mixer != 0) {
                                moby->mixer->compositor = CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(moby->object, 1);
                            }
                        }
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
