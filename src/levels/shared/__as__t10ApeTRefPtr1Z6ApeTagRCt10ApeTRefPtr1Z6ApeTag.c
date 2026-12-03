/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z6ApeTagP6ApeTag(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z6ApeTagRCt10ApeTRefPtr1Z6ApeTag(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z6ApeTagP6ApeTag(self, source->object);
    return self;
}
