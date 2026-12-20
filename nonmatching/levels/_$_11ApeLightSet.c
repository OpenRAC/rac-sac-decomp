/* _$_11ApeLightSet -- 148 bytes. FE.REL 0x0BAC38 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 6 of 37 words differ.
 * The calls and structure match, but retail holds the array address in a
 * temporary for the first count test and only later copies it into a saved
 * register, whereas the attempt puts it in the saved register directly.
 * This swaps the order in which two saved registers are stored in the
 * prologue and shifts a load and a copy. Register allocation and prologue
 * ordering class.
 *
 * Destructor for the light set. It removes every light instance, destroys
 * the instance array, and when the delete flag is set returns the object to
 * its class allocator through a virtual call.
 *
 * Reopen with the array pointer taken inside the guarded block rather than
 * held across the whole function, so it is not kept in a saved register
 * until after the first test.
 */
struct ApeLightSet;
struct ApeLightInstance;

struct ApeArray {
    void **items;                   /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
};

struct VtblEntry {
    short delta;                    /* 0x0 */
    short index;                    /* 0x2 */
    void *(*func)(void *, void *);  /* 0x4 */
};

struct ApeAllocator {
    char pad_00[0x38];
    struct VtblEntry *vtbl;         /* 0x38 */
};

struct ApeLightSet {
    char pad_00[0x38];
    struct ApeArray instances;      /* 0x38 */
};

extern struct ApeAllocator *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern void Remove__11ApeLightSetP16ApeLightInstance(struct ApeLightSet *self, struct ApeLightInstance *instance);
extern void Destroy__12ApeArrayBase(struct ApeArray *self);

void _$_11ApeLightSet(struct ApeLightSet *self, int in_charge)
{
    struct ApeArray *arr = &self->instances;
    struct ApeAllocator *alloc;
    struct VtblEntry *e;

    if (arr->count != 0) {
        struct ApeArray *p = arr;
        do {
            Remove__11ApeLightSetP16ApeLightInstance(self, (struct ApeLightInstance *)self->instances.items[0]);
        } while (p->count != 0);
    }
    Destroy__12ApeArrayBase(&self->instances);
    if (in_charge & 1) {
        alloc = GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32();
        e = &alloc->vtbl[4];
        e->func((char *)alloc + e->delta, self);
    }
}
