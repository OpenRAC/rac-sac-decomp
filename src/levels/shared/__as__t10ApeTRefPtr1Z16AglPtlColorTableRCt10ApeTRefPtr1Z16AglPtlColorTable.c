/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z16AglPtlColorTableRCt10ApeTRefPtr1Z16AglPtlColorTable(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(self, source->object);
    return self;
}
