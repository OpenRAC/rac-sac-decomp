/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z12AglPtlUVAnimRCt10ApeTRefPtr1Z12AglPtlUVAnim(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(self, source->object);
    return self;
}
