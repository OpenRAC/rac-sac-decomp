/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z17AglPtlConstrainerRCt10ApeTRefPtr1Z17AglPtlConstrainer(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(self, source->object);
    return self;
}
