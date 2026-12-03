/* Destroy the object in place before returning it to the free list. */

struct ApeFreeList;

struct ObjectVtable {
    unsigned char prefix[8];
    short destructorAdjustment;
    void (*destructor)(void *self, int flags);
};

struct FreeListObject {
    unsigned char prefix[0x2C];
    const struct ObjectVtable *vtable;
};

extern void Free__11ApeFreeListPv(struct ApeFreeList *self, void *object);

void Delete__t12ApeTFreeList1Z24ApeAnimChannelLightColorP24ApeAnimChannelLightColor(
    struct ApeFreeList *self, struct FreeListObject *value)
{
    const struct ObjectVtable *vtable = value->vtable;

    vtable->destructor((char *)value + vtable->destructorAdjustment, 2);
    Free__11ApeFreeListPv(self, value);
}
