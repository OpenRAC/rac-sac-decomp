/* Serialize__6ApeObjRQ33IFF3Obj6Header -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an object from its record in a world file: its name, matrix and scale, its definition and
 * its display flags. The fourth components of the first, third and fourth matrix rows and of the
 * scale are copied without being set, as in the retail code.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* Cross product. The vector operators build their result in a temporary and assign it; the retail code
   stores each copy, though it reads none of the temporaries again. */
static __inline__ void VecSetCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Header {
    VEC3 forward;                   /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 position;                  /* 0x18 */
    VEC3 scale;                     /* 0x24 */
    union {
        int all;
        struct {
            unsigned char unk_0 : 6;
            unsigned char unk_6 : 2;
        } bits;
    } flags;                        /* 0x30 */
    unsigned int nameHash;          /* 0x34 */
    char pad38[4];
    char name[0x20];                /* 0x3C */
    unsigned int definition;        /* 0x5C */
} Header;

typedef struct ApeIDefBase ApeIDefBase;
typedef struct ApeHashStr { unsigned int hash; char text[0]; } ApeHashStr;
typedef struct ApeObj ApeObj;

typedef struct ObjVtbl {
    char pad00[0x18];
    short getNameDelta;             /* 0x18 */
    const char *(*getName)(void *self); /* 0x1C */
    char pad20[0x28];
    short setDefDelta;              /* 0x48 */
    void (*setDef)(void *self, ApeIDefBase *def); /* 0x4C */
} ObjVtbl;

struct ApeObj {
    unsigned short unk_00;          /* 0x00 */
    unsigned short type;            /* 0x02: the kind of object, in its low 6 bits */
    char pad04[8];
    const ObjVtbl *vtbl;            /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long unk_A0 : 32; /* 0xA0 */
    unsigned long long visible : 1;
    unsigned long long unk_A0_33 : 1;
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 4;
    unsigned long long unk_A0_39 : 2;
    unsigned long long unk_A0_41 : 23;
    char padA8[0x20];
    unsigned int nameHash;          /* 0xC8 */
};

typedef struct Bool { unsigned char value; } Bool;
extern const char D_FE_00134AF0[];
extern const char D_FE_00134B00[];
extern const char D_FE_00134B38[];
extern const char D_FE_00134B68[];
extern const AVec3 _10AVec3Const$ONE;
extern void SetName__6ApeObjPCcb(ApeObj *self, const char *name, int hash);
extern void Dirty__6ApeObj(ApeObj *self);
extern ApeIDefBase *Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType(const ApeHashStr *name, int type);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);

static __inline__ void SetVec(AVec3 *out, const VEC3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = 0;
    if (IsNear(a->x, b->x, tolerance).value && IsNear(a->y, b->y, tolerance).value &&
        IsNear(a->z, b->z, tolerance).value) {
        result.value = 1;
    }
    return result;
}

static __inline__ void GetRight(AVec3 *right, const Header *header)
{
    AVec3 up;
    AVec3 forward;
    AVec3 result;

    SetVec(&up, &header->up);
    SetVec(&forward, &header->forward);
    VecSetCross(&result, &up, &forward);
    VecCopy(right, &result);
}

static __inline__ void MtxCopy(AMtx *out, const AMtx *in)
{
    vfreg r0 = EeVuLoad(&in->r[0]);
    vfreg r1 = EeVuLoad(&in->r[1]);
    vfreg r2 = EeVuLoad(&in->r[2]);
    vfreg r3 = EeVuLoad(&in->r[3]);

    *(vfreg *)&out->r[0] = r0;
    *(vfreg *)&out->r[1] = r1;
    *(vfreg *)&out->r[2] = r2;
    *(vfreg *)&out->r[3] = r3;
}

static __inline__ void SetMatrix(ApeObj *self, const AMtx *matrix)
{
    MtxCopy(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

static __inline__ void SetScaled(ApeObj *self, int on)
{
    unsigned long long value = 0;

    if (on)
        value = 1;
    self->scaled = value;
}

static __inline__ void SetVisible(ApeObj *self, int on)
{
    unsigned long long value = 0;

    if (on)
        value = 1;
    self->visible = value;
}

static __inline__ void SetObjScale(ApeObj *self, const AVec3 *scale)
{
    VecCopy(&self->scale, scale);
    SetScaled(self, !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(self);
}

static __inline__ void SetScale(ApeObj *self, const VEC3 *in)
{
    AVec3 scale;

    SetVec(&scale, in);
    SetObjScale(self, &scale);
}

static __inline__ void MakeMatrix(AMtx *out, const Header *header, const AVec3 *right)
{
    AVec3 forward;
    AVec3 up;
    AVec3 position;

    SetVec(&forward, &header->forward);
    SetVec(&up, &header->up);
    SetVec(&position, &header->position);
    VecCopy(&out->r[0], &forward);
    VecCopy(&out->r[1], right);
    VecCopy(&out->r[2], &up);
    VecCopy(&out->r[3], &position);
}

static __inline__ ApeIDefBase *FindDefinition(unsigned int hash, int type)
{
    ApeHashStr name;

    name.hash = hash;
    return Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType(&name, type);
}

int Serialize__6ApeObjRQ33IFF3Obj6Header(ApeObj *self, Header *header)
{
    AVec3 right;

    self->nameHash = header->nameHash;
    SetName__6ApeObjPCcb(self, header->name, 0);
    GetRight(&right, header);
    {
        AMtx matrix;

        MakeMatrix(&matrix, header, &right);
        SetMatrix(self, &matrix);
    }
    SetScale(self, &header->scale);
    {
        ApeIDefBase *def = FindDefinition(header->definition, self->type & 0x3F);

        if (def == 0) {
            Printf__6ApeLogPCce(D_FE_00134AF0, D_FE_00134B00, 172, D_FE_00134B38);
            Printf_NoIndent__6ApeLogPCce(D_FE_00134B68, self->vtbl->getName((char *)self + self->vtbl->getNameDelta));
        }
        self->vtbl->setDef((char *)self + self->vtbl->setDefDelta, def);
    }
    SetVisible(self, header->flags.all & 1);
    self->unk_A0_33 = (header->flags.all >> 1) & 1;
    self->unk_A0_39 = header->flags.bits.unk_6;
    return 1;
}
