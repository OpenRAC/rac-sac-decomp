/* Evaluate__13ApeAnimIKNodef -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates the node as a tree node, runs its point mass solver, then updates every
 * joint and joint child and marks the driven object as moved.
 */

typedef struct ApeJoint ApeJoint;
typedef struct ApeObj ApeObj;

typedef struct JointVtbl {
    char pad_00[0x48];
    short updateDelta;              /* 0x48 */
    short updateIndex;              /* 0x4A */
    void (*update)(void *self);     /* 0x4C */
} JointVtbl;

typedef struct ApeJointList {
    ApeJoint **items;               /* 0x00 */
    unsigned short count;           /* 0x04 */
} ApeJointList;

struct ApeJoint {
    char pad_00[0x10];
    ApeJointList children;          /* 0x10 */
    char pad_18[0x14];
    JointVtbl *vtbl;                /* 0x2C */
};

typedef struct ApeInstance {
    char pad_00[0x28];
    unsigned long long flags;       /* 0x28 */
} ApeInstance;

typedef struct ObjVtbl {
    char pad_00[0x38];
    short getInstanceDelta;         /* 0x38 */
    short getInstanceIndex;         /* 0x3A */
    ApeInstance *(*getInstance)(void *self);    /* 0x3C */
} ObjVtbl;

struct ApeObj {
    char pad_00[0xC];
    ObjVtbl *vtbl;                  /* 0x0C */
};

typedef struct ApeAnimIKNode {
    char pad_00[0x20];
    ApeJointList *joints;           /* 0x20 */
    char pad_24[4];
    char solver[0x40];              /* 0x28 */
    ApeObj *object;                 /* 0x68 */
} ApeAnimIKNode;

extern void Evaluate__15ApeAnimTreeNodef(ApeAnimIKNode *self, float time);
extern void Evaluate__18ApePointMassSolverif(void *self, int iterations, float time);
extern void Dirty__6ApeObj(ApeObj *object);

static __inline__ unsigned int Count(const ApeJointList *list)
{
    return list->count;
}

static __inline__ ApeJoint **At(ApeJointList *list, unsigned int i)
{
    return &list->items[i];
}

static __inline__ void UpdateJoint(ApeJoint *joint)
{
    joint->vtbl->update((char *)joint + joint->vtbl->updateDelta);
}

static __inline__ ApeInstance *GetInstance(ApeObj *object)
{
    return object->vtbl->getInstance((char *)object + object->vtbl->getInstanceDelta);
}

void Evaluate__13ApeAnimIKNodef(ApeAnimIKNode *self, float time)
{
    unsigned int i;
    unsigned int j;

    if (self->object != 0) {
        Evaluate__15ApeAnimTreeNodef(self, time);
        Evaluate__18ApePointMassSolverif(self->solver, 5, time);
        for (i = 0; i < Count(self->joints); i++) {
            UpdateJoint(*At(self->joints, i));
            for (j = 0; j < Count(&(*At(self->joints, i))->children); j++)
                UpdateJoint(*At(&(*At(self->joints, i))->children, j));
        }
        Dirty__6ApeObj(self->object);
        if (GetInstance(self->object) != 0)
            GetInstance(self->object)->flags |= 1LL << 56;
    }
}
