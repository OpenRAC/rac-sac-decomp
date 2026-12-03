/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z11AglPtlMoverP11AglPtlMover(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z11AglPtlMoverRCt10ApeTRefPtr1Z11AglPtlMover(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z11AglPtlMoverP11AglPtlMover(self, source->object);
    return self;
}
