/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z13AglPtlRotatorRCt10ApeTRefPtr1Z13AglPtlRotator(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(self, source->object);
    return self;
}
