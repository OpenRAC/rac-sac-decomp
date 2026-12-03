/* Release a retained object before honoring the deleting flag. */

struct RefVtable {
    unsigned char prefix[8];
    short destructorAdjustment;
    void (*destructor)(void *self, int flags);
};

struct RefObject {
    short count;
    const struct RefVtable *vtable;
};

struct RefPointer {
    struct RefObject *object;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_t10ApeTRefPtr1Z16AglPtlColorTable(struct RefPointer *self, int flags)
{
    struct RefObject *object = self->object;

    if (object && --object->count <= 0) {
        const struct RefVtable *vtable = object->vtable;
        vtable->destructor((char *)object + vtable->destructorAdjustment, 3);
    }
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
