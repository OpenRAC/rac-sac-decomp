/* Evaluate__24ApeAnimJointModifierNodef -- 852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the animation tree below the node run, then turns the joint that the node controls: the
 * parent joint's own turn is taken out, and the node's extra turn is put in.
 *
 * The retail code also computes the turn of the parent joint and the inverse of the joint's own turn
 * without using them, and keeps a copy of the joint's turn before and after the change that nothing
 * reads.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AQuat {
    float x, y, z, w;
} AQuat;

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct VMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void *(*func)();                        /* 0x04 */
} VMethod;

typedef struct ChannelMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*func)();                         /* 0x04 */
} ChannelMethod;

typedef struct ApeAnimChannel ApeAnimChannel;

typedef struct ChannelArray {
    ApeAnimChannel **data;                  /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ChannelArray;

struct ApeAnimChannel {
    char pad_00[8];
    AMtx *mtx;                              /* 0x08 */
    unsigned char dirty;                    /* 0x0C */
    unsigned char locked;                   /* 0x0D */
    ChannelArray siblings;                  /* 0x10 */
    char pad_18[0x14];
    const ChannelMethod *vtbl;              /* 0x2C */
};

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned long flags;                    /* 0x28 */
} ApeSkeleton;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
} ApeObj;

typedef struct ApeAnimJointModifierNode {
    char pad_00[0x20];
    ChannelArray *channels;                 /* 0x20 */
    const VMethod *vtbl;                    /* 0x24 */
    char pad_28[8];
    AQuat turn;                             /* 0x30 */
    ApeAnimChannel *joint;                  /* 0x40 */
    ApeAnimChannel *parentJoint;            /* 0x44 */
    ApeObj *instance;                       /* 0x48 */
} ApeAnimJointModifierNode;

extern void Evaluate__15ApeAnimTreeNodef(ApeAnimJointModifierNode *self, float time);
extern void Dirty__6ApeObj(ApeObj *self);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *mtx);
extern AMtx *Inv__4AMtx(AMtx *self);
extern AQuat *__ml__C5AQuatRC5AQuat(AQuat *out, const AQuat *self, const AQuat *other);

static __inline__ void Copy(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyMtx(AMtx *out, const AMtx *in)
{
    out->row[0] = in->row[0];
    out->row[1] = in->row[1];
    out->row[2] = in->row[2];
    out->row[3] = in->row[3];
}

static __inline__ float Length2(const AQuat *q)
{
    return q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;
}

static __inline__ void Set(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void Conjugate(AQuat *out, const AQuat *q)
{
    Set(out, -q->x, -q->y, -q->z, q->w);
}

/* The inverse of a turn. The four divisions stand on one line in the original. */
static __inline__ void Inverse(AQuat *out, const AQuat *q)
{
    AQuat conjugate;
    AQuat quotient;
    const AQuat *c = &conjugate;
    float s;

    Conjugate(&conjugate, q);
    s = Length2(q);
    quotient.x = c->x / s; quotient.y = c->y / s; quotient.z = c->z / s; quotient.w = c->w / s;
    Copy(out, &quotient);
}

static __inline__ unsigned int NumChannels(const ChannelArray *array)
{
    return array->count;
}

static __inline__ ApeAnimChannel **GetElement(const ChannelArray *array, unsigned int index)
{
    return &array->data[index];
}

static __inline__ unsigned char IsLocked(const ApeAnimChannel *channel)
{
    return channel->locked;
}

static __inline__ void UpdateChannel(ApeAnimChannel *channel)
{
    channel->vtbl[9].func((char *)channel + channel->vtbl[9].delta);
}

static __inline__ ApeAnimChannel *GetChannel(ApeAnimJointModifierNode *self, int index)
{
    return self->vtbl[9].func((char *)self + self->vtbl[9].delta, index);
}

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *obj)
{
    return obj->vtbl[7].func((char *)obj + obj->vtbl[7].delta);
}

void Evaluate__24ApeAnimJointModifierNodef(ApeAnimJointModifierNode *self, float time)
{
    Evaluate__15ApeAnimTreeNodef(self, time);

    if (self->joint) {
        AQuat rotation;
        unsigned int i;
        unsigned int j;
        AMtx mtx;

        self->joint->vtbl[3].func((char *)self->joint + self->joint->vtbl[3].delta, &rotation);

        for (i = 0; i < NumChannels(self->channels); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);

            UpdateChannel(channel);
            for (j = 0; j < NumChannels(&channel->siblings); j++) {
                UpdateChannel(*GetElement(&channel->siblings, j));
            }
        }

        if (GetSkeleton(self->instance)) {
            GetSkeleton(self->instance)->flags |= 1UL << 56;
        }
        Dirty__6ApeObj(self->instance);
        Sync__6ApeObjbT1(self->instance, 0, 0);

        CopyMtx(&mtx, self->parentJoint->mtx);
        {
            AQuat parentTurn;
            AQuat parentInverse;
            AQuat jointTurn;
            AQuat jointInverse;

            __5AQuatRC4AMtx(&parentTurn, &mtx);
            Inv__4AMtx(&mtx);
            __5AQuatRC4AMtx(&parentInverse, &mtx);
            __5AQuatRC4AMtx(&jointTurn, self->joint->mtx);
            Inverse(&jointInverse, &jointTurn);
            {
                AQuat previous;
                AQuat result;
                AQuat product;
                AQuat *r = &result;
                AQuat *p = &product;

                Copy(&previous, &rotation);
                __ml__C5AQuatRC5AQuat(p, &parentInverse, &self->turn);
                __ml__C5AQuatRC5AQuat(r, p, &jointTurn);
                Copy(&previous, &result);
                Copy(&rotation, &result);
            }
        }

        {
            ApeAnimChannel *joint = self->joint;

            if (!IsLocked(joint)) {
                joint->vtbl[2].func((char *)joint + joint->vtbl[2].delta, &rotation);
                joint->dirty = 1;
            }
        }
    }
}
