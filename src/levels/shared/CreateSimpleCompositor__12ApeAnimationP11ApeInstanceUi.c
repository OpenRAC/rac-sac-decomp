/* CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a reference to the animation, then allocates a compositor from the
 * shared allocator and sets it up to play just this animation.
 */

typedef struct ApeInstance ApeInstance;
typedef struct ApeObj ApeObj;
typedef struct ApeAnimCompositor ApeAnimCompositor;

typedef struct VtblEntry {
    short offset;                /* 0x00 */
    short index;                 /* 0x02 */
    void *(*fn)(void *self);     /* 0x04 */
} VtblEntry;

typedef struct ApeAnimation {
    char pad_00[0xC];
    VtblEntry *vtbl;             /* 0x0C */
} ApeAnimation;

typedef struct AnimAllocator {
    char pad_00[0x38];
    VtblEntry *vtbl;             /* 0x38 */
} AnimAllocator;

extern AnimAllocator *GetAllocator__t14ApeTMemClassFL2Z17ApeAnimCompositorUi96(void);
extern ApeAnimCompositor *__17ApeAnimCompositor(void *mem);
extern void SimpleCompositorInitialize__17ApeAnimCompositorP11ApeInstanceP6ApeObjUi(
    ApeAnimCompositor *self, ApeInstance *instance, ApeObj *obj, unsigned int flags);

static __inline__ void AddRef(ApeAnimation *self)
{
    self->vtbl[7].fn((char *)self + self->vtbl[7].offset);
}

static __inline__ void *Allocate(AnimAllocator *self)
{
    return self->vtbl[3].fn((char *)self + self->vtbl[3].offset);
}

/* Allocates, constructs and initialises a compositor in place. */
#define MAKE_COMPOSITOR(compositor, instance, object, flags)                                     \
    do {                                                                                         \
        (compositor) = __17ApeAnimCompositor(                                                    \
            Allocate(GetAllocator__t14ApeTMemClassFL2Z17ApeAnimCompositorUi96()));               \
        SimpleCompositorInitialize__17ApeAnimCompositorP11ApeInstanceP6ApeObjUi(                 \
            (compositor), (ApeInstance *)(instance), (ApeObj *)(object), (flags));               \
    } while (0)

ApeAnimCompositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(ApeAnimation *self, unsigned int flags)
{
    ApeAnimCompositor *compositor;

    AddRef(self);
    MAKE_COMPOSITOR(compositor, self, self, flags);
    return compositor;
}
