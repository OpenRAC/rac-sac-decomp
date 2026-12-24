/* Copy__11ApeInstanceRC11ApeInstanceQ26ApeObj10ECopyFlags -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies another instance: the object base, the light and fog groups, the shadow
 * flag, the skeleton and the physics, and creates a light manager when one is needed.
 */

typedef struct ApeSkeleton ApeSkeleton;

typedef struct ApePhysicsVtable {
    char pad_00[0x18];
    short cloneDelta;                       /* 0x18 */
    short pad_1A;
    struct ApePhysics *(*clone)(void *self); /* 0x1C */
} ApePhysicsVtable;

typedef struct ApePhysics {
    const ApePhysicsVtable *vtable;         /* 0x00 */
} ApePhysics;

typedef struct ApeInstance {
    unsigned char pad_00[0x110];
    void *light;                            /* 0x110 */
    unsigned int lightGroup;                /* 0x114 */
    unsigned int meshVisMask;               /* 0x118 */
    ApeSkeleton *skeleton;                  /* 0x11C */
    ApePhysics *physics;                    /* 0x120 */
    unsigned char pad_124[0xC];
    unsigned long long flags;               /* 0x130 */
} ApeInstance;

extern void Copy__6ApeObjRC6ApeObjQ26ApeObj10ECopyFlags(ApeInstance *self, const ApeInstance *other,
                                                        unsigned int copyFlags);
extern void Copy__11ApeSkeletonRC11ApeSkeleton(ApeSkeleton *self, const ApeSkeleton *other);
extern ApeSkeleton *Clone__11ApeSkeleton(const ApeSkeleton *self);
extern void *Create__11AglLightMgr(void);

static __inline__ unsigned char GetFogGroup(const ApeInstance *self)
{
    return (unsigned char)(self->flags >> 48) & 1;
}

static __inline__ void SetFogGroup(ApeInstance *self, unsigned int group)
{
    self->flags = (self->flags & ~(1ULL << 48)) | ((unsigned long long)(group & 1) << 48);
}

static __inline__ unsigned char GetShadowEnable(const ApeInstance *self)
{
    return (unsigned char)(self->flags >> 49) & 1;
}

static __inline__ void SetShadowEnable(ApeInstance *self, unsigned int enabled)
{
    self->flags = (self->flags & ~(1ULL << 49)) | ((unsigned long long)(enabled & 1) << 49);
}

void Copy__11ApeInstanceRC11ApeInstanceQ26ApeObj10ECopyFlags(ApeInstance *self,
                                                             const ApeInstance *other,
                                                             unsigned int copyFlags)
{
    Copy__6ApeObjRC6ApeObjQ26ApeObj10ECopyFlags(self, other, copyFlags);
    self->lightGroup = other->lightGroup;
    self->meshVisMask = other->meshVisMask;
    SetFogGroup(self, GetFogGroup(other));
    SetShadowEnable(self, GetShadowEnable(other));
    if (other->skeleton != 0) {
        if (self->skeleton != 0) {
            Copy__11ApeSkeletonRC11ApeSkeleton(self->skeleton, other->skeleton);
        } else {
            self->skeleton = Clone__11ApeSkeleton(other->skeleton);
        }
    }
    if (other->physics != 0 && self->physics == 0) {
        self->physics = other->physics->vtable->clone((char *)other->physics
                                                      + other->physics->vtable->cloneDelta);
    }
    if (other->lightGroup != 0 && self->light == 0) {
        self->light = Create__11AglLightMgr();
    }
}
