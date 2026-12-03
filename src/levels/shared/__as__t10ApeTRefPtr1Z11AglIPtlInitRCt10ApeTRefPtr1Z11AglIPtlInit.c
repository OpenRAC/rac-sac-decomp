/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z11AglIPtlInitRCt10ApeTRefPtr1Z11AglIPtlInit(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(self, source->object);
    return self;
}
