/* Initialize the instance base and install the geometry virtual table. */

struct ApeInstance;
struct InstanceView {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10F2F0[];
extern struct ApeInstance *__11ApeInstance15ApeEBaseObjType(
    struct ApeInstance *self, int type);

struct InstanceView *__18ApeEmitterInstance(struct InstanceView *self)
{
    __11ApeInstance15ApeEBaseObjType((struct ApeInstance *)self, 8);
    self->vtable = D_FE_10F2F0;
    return self;
}
