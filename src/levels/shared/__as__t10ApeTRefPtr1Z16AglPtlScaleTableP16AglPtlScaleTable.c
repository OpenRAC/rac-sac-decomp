/* Replace a retained reference and release the previous object. */

struct RefObject;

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

struct RefPointer *__as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(
    struct RefPointer *self, struct RefObject *replacement)
{
    struct RefObject *previous = self->object;

    if (previous != replacement) {
        self->object = replacement;
        if (replacement)
            ++replacement->count;
        if (previous && --previous->count <= 0) {
            const struct RefVtable *vtable = previous->vtable;

            vtable->destructor((char *)previous + vtable->destructorAdjustment, 3);
        }
    }
    return self;
}
