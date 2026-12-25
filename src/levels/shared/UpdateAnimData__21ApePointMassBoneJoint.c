/* UpdateAnimData__21ApePointMassBoneJoint -- 888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the world rotation of the joint into one relative to its parent,
 * blends it towards the rotation of the animation node and hands the result
 * to the node unless the node is locked. The inverse, the negated target and the
 * steps of the blend are built in temporaries that are stored and not all read
 * again. The results of the matrix product and the quaternion product, their
 * destinations, are not used.
 */

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct AQuat {
    float x, y, z, w;
} AQuat;

static __inline__ AQuat *CopyQuat(AQuat *dst, const AQuat *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
    return dst;
}

typedef struct ApeObj ApeObj;

typedef struct ApeBoneDef {
    char pad_00[0x64];
    short parent;                   /* 0x64 */
} ApeBoneDef;

typedef struct ApeBone {
    ApeBoneDef *def;                /* 0x00 */
    AMtx *mtx;                      /* 0x04 */
    AMtx *ltm;                      /* 0x08 */
    AVec3 *scale;                   /* 0x0C */
} ApeBone;

struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;            /* 0x0C */
    AMtx mtx;                       /* 0x10 */
};

typedef struct ApePointMassPoint {
    char pad_00[0x20];
    AVec3 position;                 /* 0x20 */
} ApePointMassPoint;

/* The animation node that receives the rotation of the joint. */
typedef struct ApeAnimJointNode {
    char pad_00[0xC];
    unsigned char hasTarget;        /* 0x0C */
    unsigned char locked;           /* 0x0D */
    char pad_0E[0x1E];
    const VMethod *vtbl;            /* 0x2C */
} ApeAnimJointNode;

typedef struct ApePointMassBoneJoint {
    unsigned int nameHash;          /* 0x00 */
    char pad_04[0xC];
    AQuat rotation;                 /* 0x10 */
    ApeAnimJointNode *node;         /* 0x20 */
    int unk_24;                     /* 0x24 */
    struct ApePointMassBoneJoint *parentJoint; /* 0x28 */
    float blend;                    /* 0x2C */
    const VMethod *vtbl;            /* 0x30 */
    char pad_34[0xC];
    ApeObj *object;                 /* 0x40 */
    ApeBone *bone;                  /* 0x44 */
    ApeBone *parentBone;            /* 0x48 */
    ApePointMassPoint *pointA;      /* 0x4C */
    ApePointMassPoint *pointB;      /* 0x50 */
    char pad_54[0xC];
    AVec3 axis;                     /* 0x60 */
} ApePointMassBoneJoint;

extern const AQuat _10AQuatConst$IDENT;
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
/* The constructor, seen as a function that returns the new quaternion by value. */
extern AQuat __5AQuatRC4AMtx(const AMtx *matrix);
extern AQuat *__ml__C5AQuatRC5AQuat(AQuat *out, const AQuat *self, const AQuat *rhs);

static __inline__ float Dot(const AQuat *a, const AQuat *b)
{
    float x = a->x * b->x;
    float y = a->y * b->y;
    float z = a->z * b->z;
    float w = a->w * b->w;
    return x + y + z + w;
}

static __inline__ void SetQuat(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void Divide(AQuat *out, const AQuat *q, float s)
{
    AQuat result;

    result.x = q->x / s; result.y = q->y / s; result.z = q->z / s;
    result.w = q->w / s;
    CopyQuat(out, &result);
}

static __inline__ AQuat *Conjugate(AQuat *out, const AQuat *q)
{
    SetQuat(out, -q->x, -q->y, -q->z, q->w);
    return out;
}

static __inline__ void Invert(AQuat *self)
{
    AQuat inverse;
    AQuat conjugate;
    float length = Dot(self, self);

    Divide(&inverse, Conjugate(&conjugate, self), length);
    CopyQuat(self, &inverse);
}

static __inline__ void Negate(AQuat *out, const AQuat *q)
{
    AQuat result;

    result.x = -q->x;
    result.y = -q->y;
    result.z = -q->z;
    result.w = -q->w;
    CopyQuat(out, &result);
}

static __inline__ void Subtract(AQuat *out, const AQuat *a, const AQuat *b)
{
    AQuat result;

    result.x = a->x - b->x;
    result.y = a->y - b->y;
    result.z = a->z - b->z;
    result.w = a->w - b->w;
    CopyQuat(out, &result);
}

static __inline__ void Add(AQuat *out, const AQuat *a, const AQuat *b)
{
    AQuat result;

    result.x = a->x + b->x;
    result.y = a->y + b->y;
    result.z = a->z + b->z;
    result.w = a->w + b->w;
    CopyQuat(out, &result);
}

static __inline__ void Scale(AQuat *out, const AQuat *q, float s)
{
    SetQuat(out, q->x * s, q->y * s, q->z * s, q->w * s);
}

/* Blends from one rotation to another along the shorter way round. */
static __inline__ void Blend(AQuat *out, const AQuat *from, const AQuat *to, float t)
{
    AQuat target;
    const AQuat *near = CopyQuat(&target, to);

    {
        float dot = Dot(from, to);

        if (dot < 0.0f) {
            AQuat negated;

            Negate(&negated, to);
            CopyQuat(&target, &negated);
        }
    }
    {
        AQuat step;
        AQuat difference;

        Subtract(&difference, near, from);
        Scale(&step, &difference, t);
        Add(out, from, &step);
    }
}

static __inline__ const AQuat *GetRotation(ApeAnimJointNode *self)
{
    return ((const AQuat *(*)())self->vtbl[22].func)((char *)self + self->vtbl[22].delta);
}

static __inline__ void SetTarget(ApeAnimJointNode *self, const AQuat *rotation)
{
    if (!self->locked) {
        self->vtbl[20].func((char *)self + self->vtbl[20].delta, rotation);
        self->hasTarget = 1;
    }
}

static __inline__ const AMtx *Multiply(AMtx *out, const AMtx *a, const AMtx *b)
{
    Mul__4AMtxRC4AMtxT1(out, a, b);
    return out;
}

static __inline__ void AssignQuat(AQuat *self, AQuat value)
{
    CopyQuat(self, &value);
}

static __inline__ void SetFromProduct(AQuat *self, const AMtx *a, const AMtx *b)
{
    AMtx m;
    AQuat q;
    const AMtx *product = Multiply(&m, a, b);

    q = __5AQuatRC4AMtx(product);
    CopyQuat(self, &q);
}

void UpdateAnimData__21ApePointMassBoneJoint(ApePointMassBoneJoint *self)
{
    AQuat parent;

    CopyQuat(&parent, &_10AQuatConst$IDENT);
    if (self->parentJoint != 0) {
        CopyQuat(&parent, &self->parentJoint->rotation);
    } else if (self->parentBone != 0) {
        SetFromProduct(&parent, self->parentBone->ltm, &self->object->mtx);
    } else {
        AssignQuat(&parent, __5AQuatRC4AMtx(&self->object->mtx));
    }
    Invert(&parent);
    {
        AQuat rotation;
        AQuat blended;

        __ml__C5AQuatRC5AQuat(&rotation, &parent, &self->rotation);
        Blend(&blended, &rotation, GetRotation(self->node), 1.0f - self->blend);
        CopyQuat(&rotation, &blended);
        SetTarget(self->node, &rotation);
    }
}
