/* RATCHET_GetHeroJoints__FP4Moby -- 4684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the joints of the hero after his animation: places the weapon in his hand and the one worn on the
 * other side, corrects their size, splashes at the feet and moves what is attached to him.
 * The retail code also tests twice the pointer to the matrix of the hand, which is never null, gives that
 * matrix the identity although it is always overwritten before it is read, and computes a matrix for the
 * second weapon that the next copy replaces before it is read. The fourth components of the matrix rows
 * copied to the models, and of the scale measured from them, are never set. When a scale is reset to one,
 * the retail code still compares it with one to set the scale flag.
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

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Four rows of three floats, each padded to 16 bytes. */
typedef struct MATRIX43 {
    float m[4][4];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), src->m[0]);
    AVec3_FromRow(Row(m, 1), src->m[1]);
    AVec3_FromRow(Row(m, 2), src->m[2]);
    AVec3_FromRow(Row(m, 3), src->m[3]);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        Object_SetScale(object, &scale);
    else if (object->def->typeId == 0x6B11F90E)
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nextForm;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby {
    MATRIX43 mtx;                   /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    float alpha;                    /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[3];
    unsigned char glow;             /* 0x79 */
    char pad_7A;
    unsigned char section;          /* 0x7B */
    ApeObj *ownObject;              /* 0x7C */
};

static __inline__ VEC3 *GetPos(Moby *moby)
{
    return (VEC3 *)moby->mtx.m[3];
}

/* Gives the model of a moby the matrix of the moby. */
static __inline__ void Moby_UpdateObject(Moby *moby)
{
    ApeObj *object = moby->object;

    if (object != 0)
        Object_SetScaledMatrix(object, &moby->mtx);
}

typedef struct Row4 {
    float x, y, z, w;
} Row4;

typedef struct MATRIX4 {
    Row4 right;                     /* 0x00 */
    Row4 up;                        /* 0x10 */
    Row4 forward;                   /* 0x20 */
    Row4 pos;                       /* 0x30 */
} MATRIX4;

/* The moby of a player and the flags stored after it, tested as one 64-bit word. */
union MobyAndFlags {
    Moby *moby;
    unsigned long flags;
};

typedef struct Ratchet {
    MATRIX4 mtx;                    /* 0x000 */
    char pad_040[0x220];
    union MobyAndFlags link;        /* 0x260 */
    char pad_268[0x38];
    float drop;                     /* 0x2A0 */
    char pad_2A4[0xC8];
    float weaponScale;              /* 0x36C */
    unsigned char scaleWeapon;      /* 0x370 */
    char pad_371[0x43];
    Moby *weapon;                   /* 0x3B4 */
    Moby *offhand;                  /* 0x3B8 */
    char pad_3BC[0x1B4];
    char effects[0x520];            /* 0x570 */
    unsigned char jointsRead;       /* 0xA90 */
    char pad_A91[0xF7];
    unsigned char rightSplash;      /* 0xB88 */
    unsigned char leftSplash;       /* 0xB89 */
    char pad_B8A[0xE];
    Moby *backpack;                 /* 0xB98 */
} Ratchet;

typedef struct MobyVars {
    char pad_00[0xB8];
    Ratchet *ratchet;               /* 0xB8 */
} MobyVars;

typedef struct WeaponType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} WeaponType;

extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern int D_L03_00296050;
extern void RATCHET_FootSplash__FP7RATCHETUi(Ratchet *self, unsigned int bone);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(Ratchet *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(Ratchet *player);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int scaled, int unit);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int scaled, int unit);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern void ArenaLizardThugHomingbeacon_SetPosTarget__FP4VEC3(const VEC3 *pos);
extern void DEBUGDRAW_DrawAxes__FPC7MATRIX4fbN22(const MATRIX4 *matrix, float size, int x, int y, int z);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void RATCHET_UpdateAttachClank__FP7RATCHET(Ratchet *self);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void ShockRocket_UpdateFeetStatic__FP4Moby(Moby *self);

/* Gives a vector a length, unless it is nearly null. */
static __inline__ void SetLength(VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.536743e-07f)) {
        float scale = length / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

void RATCHET_GetHeroJoints__FP4Moby(Moby *self)
{
    Ratchet *ratchet = ((MobyVars *)self->anim)->ratchet;

    if (!(self->flags & 0x20)) {
        MATRIX4 bone;
        VEC3 hand;
        MATRIX4 *matrix;
        int mode;

        if (ratchet->rightSplash) {
            RATCHET_FootSplash__FP7RATCHETUi(ratchet, 0x66);
            ratchet->rightSplash = 0;
        } else if (ratchet->leftSplash) {
            RATCHET_FootSplash__FP7RATCHETUi(ratchet, 0x5F);
            ratchet->leftSplash = 0;
        }
        bone = g_identityMatrix;
        if (ratchet->backpack != 0)
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, GetPos(ratchet->backpack), 3, 1, 0);
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &hand, 3, 1, 0);
        ArenaLizardThugHomingbeacon_SetPosTarget__FP4VEC3(&hand);
        mode = WEAPON_GetCurrWeapMode__FP6PLAYER(ratchet);
        if ((mode >= 1 && mode <= 3) || mode == 8 || mode == 5 || mode == 6 || mode == 0x11) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(ratchet->link.moby, &bone, 0x38, 1, 0);
            matrix = &bone;
            if (D_L03_00296050)
                DEBUGDRAW_DrawAxes__FPC7MATRIX4fbN22(&bone, 1.0f, 1, 1, 1);
        } else if (mode == 7 || mode == 4 || mode == 0x10) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(ratchet->link.moby, &bone, 0x37, 1, 0);
            matrix = &bone;
        } else {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(ratchet->link.moby, &bone, 0x36, 1, 0);
            matrix = &bone;
        }
        if (matrix != 0 && ratchet->weapon != 0 && !(ratchet->link.flags & (1UL << 43))
            && !FIRSTPERSON_IsActive__FP6PLAYER(ratchet) && !(ratchet->link.flags & (1UL << 57))) {
            /* The retail code also copies the matrix into a local that nothing reads. */
            MATRIX4 saved = *matrix;

            *(MATRIX4 *)&ratchet->weapon->mtx = bone;
            ratchet->mtx.pos.w = 1.0f;
            ((MATRIX4 *)&ratchet->link.moby->mtx)->pos.w = 1.0f;
            if (ratchet->scaleWeapon) {
                float scale = ratchet->weaponScale;

                SetLength((VEC3 *)&((MATRIX4 *)&ratchet->weapon->mtx)->forward, scale);
                SetLength((VEC3 *)&((MATRIX4 *)&ratchet->weapon->mtx)->up, scale);
                SetLength((VEC3 *)&((MATRIX4 *)&ratchet->weapon->mtx)->right, scale);
            }
            Moby_UpdateObject(ratchet->weapon);
        }
        if (matrix != 0 && ratchet->offhand != 0 && !(ratchet->link.flags & (1UL << 43))
            && !FIRSTPERSON_IsActive__FP6PLAYER(ratchet) && !(ratchet->link.flags & (1UL << 57))) {
            MATRIX4 local = *ANIM_GetBoneMatrix__FPC4MobyUib(ratchet->link.moby, 0x4C, 1);

            ratchet->mtx.pos.w = 1.0f;
            ((MATRIX4 *)&ratchet->link.moby->mtx)->pos.w = 1.0f;
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1((MATRIX4 *)&ratchet->offhand->mtx, &local, (MATRIX4 *)&ratchet->link.moby->mtx);
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(ratchet->link.moby, &bone, 0x4C, 1, 0);
            *(MATRIX4 *)&ratchet->offhand->mtx = bone;
            if (ratchet->scaleWeapon) {
                float scale = ratchet->weaponScale;

                SetLength((VEC3 *)&((MATRIX4 *)&ratchet->offhand->mtx)->forward, scale);
                SetLength((VEC3 *)&((MATRIX4 *)&ratchet->offhand->mtx)->up, scale);
                SetLength((VEC3 *)&((MATRIX4 *)&ratchet->offhand->mtx)->right, scale);
            }
            Moby_UpdateObject(ratchet->offhand);
            Negate((VEC3 *)&((MATRIX4 *)&ratchet->offhand->mtx)->forward);
            Negate((VEC3 *)&((MATRIX4 *)&ratchet->offhand->mtx)->up);
        }
        RATCHET_UpdateAttachClank__FP7RATCHET(ratchet);
        if (ratchet->weapon != 0)
            ((MATRIX4 *)&ratchet->weapon->mtx)->pos.y += ratchet->drop;
        if (ratchet->offhand != 0)
            ((MATRIX4 *)&ratchet->offhand->mtx)->pos.y += ratchet->drop;
        ratchet->jointsRead = 1;
        PostAnimCallback__21EffectCallbackManagerP4Moby(ratchet->effects, self);
        if (ratchet->weapon != 0 && ((WeaponType *)ratchet->weapon->type)->id == 0x6800B8FD
            && GADGET_IsModInstalled__FUiUi(5, 0xA))
            ShockRocket_UpdateFeetStatic__FP4Moby(ratchet->weapon);
    }
}
