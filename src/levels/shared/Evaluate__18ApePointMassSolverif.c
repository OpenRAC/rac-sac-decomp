/* Evaluate__18ApePointMassSolverif -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the point masses of an object by one time step: takes the points over from
 * the skeleton, lets the constraints pull on them the given number of times,
 * updates the points and then the bones of the joints, and marks the skeleton of
 * the object as changed before and after.
 *
 * The retail code also walks over all points at the end in a loop with an empty
 * body.
 */

typedef struct VirtualMethod {
    short offset;               /* 0x00 */
    short index;                /* 0x02 */
    void (*call)();             /* 0x04 */
} VirtualMethod;

typedef void (*TimeStepMethod)(void *self, float dt);

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned long long flags;   /* 0x28 */
} ApeSkeleton;

typedef struct SkeletonMethod {
    short offset;               /* 0x00 */
    short index;                /* 0x02 */
    ApeSkeleton *(*call)();     /* 0x04 */
} SkeletonMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    SkeletonMethod *vtable;     /* 0x0C */
} ApeObj;

typedef struct ApeArray {
    void *items;                /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short growBy;               /* 0x0C */
    int flags;                  /* 0x10 */
} ApeArray;

typedef struct ApePointMassSolver {
    ApeObj *object;             /* 0x00 */
    ApeArray constraints;       /* 0x04 */
    ApeArray joints;            /* 0x18 */
    ApeArray points;            /* 0x2C */
} ApePointMassSolver;

typedef struct ApePointMassPoint {
    char pad_00[0x64];
    VirtualMethod *vtable;      /* 0x64 */
} ApePointMassPoint;

typedef struct ApePointMassConstraint {
    char pad_00[8];
    VirtualMethod *vtable;      /* 0x08 */
} ApePointMassConstraint;

typedef struct ApePointMassJoint {
    char pad_00[0x30];
    VirtualMethod *vtable;      /* 0x30 */
} ApePointMassJoint;

extern void Dirty__6ApeObj(ApeObj *object);
extern void Sync__6ApeObjbT1(ApeObj *object, int force, int recurse);

static __inline__ int Count(const ApeArray *array)
{
    return array->count;
}

static __inline__ void **At(const ApeArray *array, int i)
{
    return (void **)array->items + i;
}

static __inline__ ApePointMassPoint *Point(const ApePointMassSolver *self, int i)
{
    return *(ApePointMassPoint **)At(&self->points, i);
}

static __inline__ ApePointMassConstraint *Constraint(const ApePointMassSolver *self, int i)
{
    return *(ApePointMassConstraint **)At(&self->constraints, i);
}

static __inline__ ApePointMassJoint *Joint(const ApePointMassSolver *self, int i)
{
    return *(ApePointMassJoint **)At(&self->joints, i);
}

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *object)
{
    return object->vtable[7].call((char *)object + object->vtable[7].offset);
}

/* Marks the object and its skeleton as changed. */
static __inline__ void MarkChanged(ApePointMassSolver *self)
{
    Dirty__6ApeObj(self->object);
    if (GetSkeleton(self->object) != 0)
        GetSkeleton(self->object)->flags |= 1ULL << 56;
}

void Evaluate__18ApePointMassSolverif(ApePointMassSolver *self, int iterations, float dt)
{
    unsigned int i;
    int j;

    MarkChanged(self);
    Sync__6ApeObjbT1(self->object, 0, 1);
    for (i = 0; i < Count(&self->points); i++) {
        ApePointMassPoint *point = Point(self, i);

        point->vtable[2].call((char *)point + point->vtable[2].offset, 0);
        point = Point(self, i);
        ((TimeStepMethod)point->vtable[4].call)((char *)point + point->vtable[4].offset, dt);
    }
    for (j = 0; j < Count(&self->constraints); j++) {
        ApePointMassConstraint *constraint = Constraint(self, j);

        constraint->vtable[3].call((char *)constraint + constraint->vtable[3].offset);
    }
    for (j = 0; j < iterations; j++) {
        for (i = 0; i < Count(&self->points); i++) {
            ApePointMassPoint *point = Point(self, i);

            point->vtable[3].call((char *)point + point->vtable[3].offset);
        }
        for (i = 0; i < Count(&self->constraints); i++) {
            ApePointMassConstraint *constraint = Constraint(self, i);

            constraint->vtable[2].call((char *)constraint + constraint->vtable[2].offset);
        }
        for (i = 0; i < Count(&self->points); i++) {
            ApePointMassPoint *point = Point(self, i);

            point->vtable[6].call((char *)point + point->vtable[6].offset);
        }
    }
    for (i = 0; i < Count(&self->points); i++) {
        ApePointMassPoint *point = Point(self, i);

        ((TimeStepMethod)point->vtable[5].call)((char *)point + point->vtable[5].offset, dt);
    }
    for (i = 0; i < Count(&self->joints); i++) {
        ApePointMassJoint *joint = Joint(self, i);

        joint->vtable[2].call((char *)joint + joint->vtable[2].offset);
    }
    for (i = 0; i < Count(&self->joints); i++) {
        ApePointMassJoint *joint = Joint(self, i);

        joint->vtable[3].call((char *)joint + joint->vtable[3].offset);
    }
    MarkChanged(self);
    for (i = 0; i < Count(&self->points); i++)
        ;
}
