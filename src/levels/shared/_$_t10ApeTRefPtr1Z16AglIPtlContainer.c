/* Release the retained object, then honor the deleting flag. */

struct ObjectVtable {
    unsigned char prefix[0x28];
    short adjustment;
    void (*release)(void *object);
};

struct RetainedObject {
    unsigned char prefix[0x44];
    const struct ObjectVtable *vtable;
};

struct RefPointer {
    struct RetainedObject *object;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *allocation, int pool);

void _$_t10ApeTRefPtr1Z16AglIPtlContainer(struct RefPointer *reference, int flags)
{
    struct RetainedObject *object = reference->object;

    if (object) {
        const struct ObjectVtable *vtable = object->vtable;
        vtable->release((unsigned char *)object + vtable->adjustment);
    }
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(reference, 0);
}
