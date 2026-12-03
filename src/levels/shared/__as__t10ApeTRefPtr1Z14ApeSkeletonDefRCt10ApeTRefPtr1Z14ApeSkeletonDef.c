/* Assign the underlying pointer and return the destination reference. */

struct RefObject;

struct RefPointer {
    struct RefObject *object;
};

extern struct RefPointer *__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(
    struct RefPointer *self, struct RefObject *object);

struct RefPointer *__as__t10ApeTRefPtr1Z14ApeSkeletonDefRCt10ApeTRefPtr1Z14ApeSkeletonDef(
    struct RefPointer *self, const struct RefPointer *source)
{
    __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(self, source->object);
    return self;
}
