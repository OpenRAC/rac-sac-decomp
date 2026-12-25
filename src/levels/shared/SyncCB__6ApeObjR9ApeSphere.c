/* SyncCB__6ApeObjR9ApeSphere -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Synchronises an object while its parent is being synchronised: rebuilds the
 * local-to-world matrix and the bounding spheres, visits the children, grows
 * the sphere of the parent and notifies the object. The results of the matrix
 * calls, their destinations, and of the visits to the children are not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct ApeSphere {
    float x, y, z, radius;
} ApeSphere;

typedef struct ApeObj ApeObj;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;            /* 0x0C */
    AMtx mtx;                       /* 0x10 */
    AMtx ltm;                       /* 0x50 */
    u128 scale;                     /* 0x90 */
    AMtx *animMtx;                  /* 0xA0 */
    unsigned long long unk_A4_0 : 1;
    unsigned long long unk_A4_1 : 1;
    unsigned long long scaled : 1;
    unsigned long long unk_A4_3 : 1;
    unsigned long long dirty : 1;
    char pad_A8[0x28];
    ApeSphere bsphere;              /* 0xD0 */
    ApeSphere hierarchySphere;      /* 0xE0 */
    ApeObj *parent;                 /* 0xF0 */
    char pad_F4[4];
    ApeObj *sibling;                /* 0xF8 */
    ApeObj *child;                  /* 0xFC */
};

extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);

extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const u128 *scale);
extern void CalcBSphere__6ApeObj(ApeObj *self);
extern void ExpandTo__9ApeSphereRC9ApeSphere(ApeSphere *self, const ApeSphere *other);

static __inline__ void SyncLTM(ApeObj *self, const AMtx *local, const AMtx *parent)
{
    Mul__4AMtxRC4AMtxT1(&self->ltm, local, parent);
    self->dirty = 0;
}

static __inline__ unsigned char IsScaled(const ApeObj *self)
{
    return self->scaled;
}

static __inline__ void CopySphere(ApeSphere *dst, const ApeSphere *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->radius = src->radius;
}

int SyncCB__6ApeObjR9ApeSphere(ApeObj *self, ApeSphere *sphere)
{
    AMtx local;
    ApeObj *parent = self->parent;
    ApeObj *child;

    Mul__4AMtxRC4AMtxT1(&local, self->animMtx, &self->mtx);
    SyncLTM(self, &local, &parent->ltm);
    CalcBSphere__6ApeObj(self);
    CopySphere(&self->hierarchySphere, &self->bsphere);
    for (child = self->child; child != 0; child = child->sibling) {
        SyncCB__6ApeObjR9ApeSphere(child, &self->hierarchySphere);
    }
    ExpandTo__9ApeSphereRC9ApeSphere(sphere, &self->hierarchySphere);
    if (IsScaled(self)) PreScale__4AMtxRC5AVec3(&self->ltm, &self->scale);
    self->vtbl[4].func((char *)self + self->vtbl[4].delta, 1);
    return 1;
}
