/* __21ApePointMassBoneJointP6ApeObjUiP17ApePointMassPointT3 -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a joint between two points for a bone of an object. If the object has the bone, the
 * offset between the points is converted to the space of the bone.
 *
 * As in the retail code, the virtual table of the base class and a zero name are stored first and
 * replaced later. The position of the second point is stored in the offset before the difference
 * replaces it, and the difference is also stored in a temporary on the stack that is never read.
 */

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

typedef struct VirtualCall {
    short delta;                /* 0x00: added to the object */
    short unk_02;               /* 0x02 */
    void (*function)(void *self, const AVec3 *vec, float value); /* 0x04 */
} VirtualCall;

typedef struct PointVtbl {
    VirtualCall unk_00[7];      /* 0x00 */
    VirtualCall accumulateConstraint; /* 0x38 */
} PointVtbl;

typedef struct ApePointMassPoint {
    AVec3 velocity;             /* 0x00 */
    AVec3 force;                /* 0x10 */
    AVec3 position;             /* 0x20 */
    AVec3 constraintSum;        /* 0x30 */
    AVec3 oldPosition;          /* 0x40 */
    unsigned char hasGravity;   /* 0x50 */
    unsigned char hasMomentum;  /* 0x51 */
    unsigned char fixed;        /* 0x52 */
    float drag;                 /* 0x54 */
    float momentum;             /* 0x58 */
    float mass;                 /* 0x5C */
    float constraintWeight;     /* 0x60 */
    const struct PointVtbl *vtbl; /* 0x64 */
} ApePointMassPoint;

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecSetDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void MtxCopyRows(AMtx *out, const AMtx *a)
{
    VecCopy(&out->r[0], &a->r[0]);
    VecCopy(&out->r[1], &a->r[1]);
    VecCopy(&out->r[2], &a->r[2]);
    VecCopy(&out->r[3], &a->r[3]);
}

typedef struct AQuat {
    float x;
    float y;
    float z;
    float w;
} AQuat;

typedef struct ApeBoneDef {
    int unk_00[25];             /* 0x00 */
    short parent;               /* 0x64 */
} ApeBoneDef;

typedef struct ApeBone {
    const ApeBoneDef *def;      /* 0x00 */
    int unk_04;                 /* 0x04 */
    const AMtx *mtx;            /* 0x08 */
    const AVec3 *scale;         /* 0x0C */
} ApeBone;

typedef struct ApeSkeleton {
    int unk_00[12];             /* 0x00 */
    ApeBone *bone;              /* 0x30 */
} ApeSkeleton;

typedef struct ApeHashStr {
    unsigned int hash;          /* 0x00 */
    int unk_04;                 /* 0x04 */
} ApeHashStr;

typedef struct ObjVtbl {
    int unk_00[14];             /* 0x00 */
    short getSkeletonDelta;     /* 0x38 */
    short unk_3A;               /* 0x3A */
    ApeSkeleton *(*getSkeleton)(void *self); /* 0x3C */
} ObjVtbl;

typedef struct ApeObj {
    int unk_00[3];              /* 0x00 */
    const ObjVtbl *vtbl;        /* 0x0C */
    AMtx mtx;                   /* 0x10 */
} ApeObj;

typedef struct ApePointMassJoint {
    ApeHashStr name;            /* 0x00 */
    int unk_08[2];              /* 0x08 */
    AQuat rotation;             /* 0x10 */
    int unk_20[4];              /* 0x20 */
    const void *vtbl;           /* 0x30 */
    int unk_34[3];              /* 0x34 */
    ApeObj *obj;                /* 0x40 */
    ApeBone *bone;              /* 0x44 */
    ApeBone *parent;            /* 0x48 */
    ApePointMassPoint *point0;  /* 0x4C */
    ApePointMassPoint *point1;  /* 0x50 */
    int unk_54[3];              /* 0x54 */
    AVec3 offset;               /* 0x60 */
} ApePointMassJoint;

extern const int _vt$17ApePointMassJoint[];
extern const int _vt$21ApePointMassBoneJoint[];
extern const AQuat _10AQuatConst$IDENT;
extern int FindBone__C11ApeSkeletonRC10ApeHashStr(const ApeSkeleton *self, const ApeHashStr *name);
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);
extern AVec3 *InvMul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);

static __inline__ void QuatCopy(AQuat *out, const AQuat *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *obj)
{
    return obj->vtbl->getSkeleton((char *)obj + obj->vtbl->getSkeletonDelta);
}

static __inline__ ApeHashStr *MakeName(ApeHashStr *self, unsigned int hash)
{
    self->hash = hash;
    return self;
}

static __inline__ void GetBoneMatrix(AMtx *out, const ApeBone *bone, const AMtx *mtx)
{
    AMtx local;

    MtxCopyRows(&local, bone->mtx);
    PreScale__4AMtxRC5AVec3(&local, bone->scale);
    Mul__4AMtxRC4AMtxT1(out, &local, mtx);
}

ApePointMassJoint *__21ApePointMassBoneJointP6ApeObjUiP17ApePointMassPointT3(ApePointMassJoint *self, ApeObj *obj,
    unsigned int hash, ApePointMassPoint *point0, ApePointMassPoint *point1)
{
    ApeHashStr name;
    const ApeSkeleton *skeleton;
    int index;

    self->vtbl = _vt$17ApePointMassJoint;
    self->name.hash = 0;
    QuatCopy(&self->rotation, &_10AQuatConst$IDENT);
    self->point0 = point0;
    self->point1 = point1;
    self->vtbl = _vt$21ApePointMassBoneJoint;
    self->unk_20[0] = 0;
    self->unk_20[1] = 0;
    self->unk_20[2] = 0;
    self->unk_20[3] = 0;
    self->obj = obj;
    self->bone = 0;
    skeleton = GetSkeleton(obj);
    index = FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, MakeName(&name, hash));
    if (index != -1) {
        self->bone = &GetSkeleton(obj)->bone[index];
        index = self->bone->def->parent;
        if (index != -1) {
            self->parent = &GetSkeleton(obj)->bone[index];
        }
        VecCopy(&self->offset, &self->point1->position);
        VecSetDifference(&self->offset, &self->point0->position, &self->offset);
        {
            AMtx mtx;

            GetBoneMatrix(&mtx, self->bone, &obj->mtx);
            InvMul33__5AVec3RC4AMtx(&self->offset, &mtx);
        }
    }
    self->name.hash = hash;
    return self;
}
