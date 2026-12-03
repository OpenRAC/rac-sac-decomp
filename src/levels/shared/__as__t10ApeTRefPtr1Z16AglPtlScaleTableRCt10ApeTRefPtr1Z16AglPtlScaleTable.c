/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z16AglPtlScaleTableRCt10ApeTRefPtr1Z16AglPtlScaleTable(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(self, source->object);
    return self;
}
