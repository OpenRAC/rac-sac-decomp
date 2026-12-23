/* AddJoint__18ApePointMassSolverUiP17ApePointMassPointT2f -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a joint between two points that drives a bone of the solver's
 * object, links it to the joint of the parent bone and adds it to the solver.
 * Returns 0 if the object has no skeleton.
 */

typedef struct VirtualMethod {
    short offset;               /* 0x00 */
    short index;                /* 0x02 */
    void *(*call)();            /* 0x04 */
} VirtualMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    VirtualMethod *vtable;      /* 0x0C */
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

typedef struct ApePointMassPoint ApePointMassPoint;

typedef struct ApePointMassJoint {
    char pad_00[0x28];
    struct ApePointMassJoint *parent; /* 0x28 */
    float weight;               /* 0x2C */
    VirtualMethod *vtable;      /* 0x30 */
    char pad_34[0x3C];
} ApePointMassJoint;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApePointMassJoint *__21ApePointMassBoneJointP6ApeObjUiP17ApePointMassPointT3(void *self, ApeObj *object, unsigned int bone, ApePointMassPoint *start, ApePointMassPoint *end);
extern void Append__t9ApeTArray1ZP17ApePointMassJointRCP17ApePointMassJoint(ApeArray *array, ApePointMassJoint *const *item);

static __inline__ int Count(const ApeArray *array)
{
    return array->count;
}

static __inline__ ApePointMassJoint **At(const ApeArray *array, int i)
{
    return (ApePointMassJoint **)array->items + i;
}

ApePointMassJoint *AddJoint__18ApePointMassSolverUiP17ApePointMassPointT2f(ApePointMassSolver *self, unsigned int bone, ApePointMassPoint *start, ApePointMassPoint *end, float weight)
{
    if (self->object->vtable[7].call((char *)self->object + self->object->vtable[7].offset)) {
        ApePointMassJoint *joint = __21ApePointMassBoneJointP6ApeObjUiP17ApePointMassPointT3(
            _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApePointMassJoint), 0, 16), self->object, bone, start, end);
        ApePointMassJoint *item;
        int i;

        joint->weight = weight;
        for (i = 0; i < Count(&self->joints); i++) {
            ApePointMassJoint *other = *At(&self->joints, i);

            if (other->vtable[5].call((char *)other + other->vtable[5].offset)
                == joint->vtable[6].call((char *)joint + joint->vtable[6].offset)) {
                joint->parent = *At(&self->joints, i);
                break;
            }
        }
        item = joint;
        Append__t9ApeTArray1ZP17ApePointMassJointRCP17ApePointMassJoint(&self->joints, &item);
        return joint;
    }
    return 0;
}
