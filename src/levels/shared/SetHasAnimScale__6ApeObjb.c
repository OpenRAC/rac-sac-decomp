/* SetHasAnimScale__6ApeObjb -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the animated scale flag of the object and, when the object has a skeleton, of the skeleton.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned long long pad_bits : 57;   /* 0x28 */
    unsigned long long hasAnimScale : 1;
} ApeSkeleton;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtable;              /* 0x0C */
    char pad_10[0x90];
    unsigned long long pad_bits : 35;   /* 0xA0 */
    unsigned long long hasAnimScale : 1;
} ApeObj;

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *self)
{
    const VMethod *method = &self->vtable[7];

    return ((ApeSkeleton *(*)(void *))method->func)((char *)self + method->delta);
}

static __inline__ void SetSkeletonAnimScale(ApeSkeleton *skeleton, int on)
{
    skeleton->hasAnimScale = on;
}

void SetHasAnimScale__6ApeObjb(ApeObj *self, unsigned int on)
{
    self->hasAnimScale = on;
    if (GetSkeleton(self) != 0) {
        SetSkeletonAnimScale(GetSkeleton(self), on);
    }
}
