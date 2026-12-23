/* _$_11ApeLightSet -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor of a light set: removes every light instance, destroys the
 * instance array and gives the object back to its allocator when asked to.
 */
typedef struct ApeLightInstance ApeLightInstance;

typedef struct {
    ApeLightInstance **items;       /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
} ApeArray;

typedef struct {
    short delta;                    /* 0x0 */
    short index;                    /* 0x2 */
    void (*func)(void *self, void *object);     /* 0x4 */
} VtblEntry;

typedef struct {
    char pad_00[0x38];
    VtblEntry *vtable;              /* 0x38 */
} ApeAllocator;

typedef struct {
    char pad_00[0x38];
    ApeArray instances;             /* 0x38 */
} ApeLightSet;

extern ApeAllocator *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern void Remove__11ApeLightSetP16ApeLightInstance(ApeLightSet *self, ApeLightInstance *instance);
extern void Destroy__12ApeArrayBase(ApeArray *self);

static __inline__ unsigned int Count(const ApeArray *array)
{
    return array->count;
}

static __inline__ void Free(ApeAllocator *allocator, void *object)
{
    VtblEntry *entry = &allocator->vtable[4];

    entry->func((char *)allocator + entry->delta, object);
}

void _$_11ApeLightSet(ApeLightSet *self, int in_charge)
{
    while (Count(&self->instances) != 0) {
        Remove__11ApeLightSetP16ApeLightInstance(self, self->instances.items[0]);
    }
    Destroy__12ApeArrayBase(&self->instances);
    if (in_charge & 1) {
        Free(GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(), self);
    }
}
