/* Initialize the instance base and install the geometry virtual table. */

struct ApeInstance;
struct InstanceView {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10F258[];
extern struct ApeInstance *__11ApeInstance15ApeEBaseObjType(
    struct ApeInstance *self, int type);

struct InstanceView *__17ApeCameraInstance(struct InstanceView *self)
{
    __11ApeInstance15ApeEBaseObjType((struct ApeInstance *)self, 9);
    self->vtable = D_FE_10F258;
    return self;
}
