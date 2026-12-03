/* Replace the current tag and release its retained reference. */

struct RefObject {
    unsigned short count;
};

struct RefPointer {
    struct RefObject *tag;
};

extern void Release__6RefObject(struct RefObject *tag);

struct RefPointer *__as__t10ApeTRefPtr1Z6ApeTagP6ApeTag(
    struct RefPointer *self, struct RefObject *replacement)
{
    struct RefObject *previous = self->tag;

    if (previous != replacement) {
        self->tag = replacement;
        if (replacement)
            ++replacement->count;
        if (previous)
            Release__6RefObject(previous);
    }
    return self;
}
