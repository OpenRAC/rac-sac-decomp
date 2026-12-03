/* Initialize the material base and install the material virtual table. */

struct AglMaterialBase;
struct MaterialView {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10E038[];
extern struct AglMaterialBase *__15AglMaterialBase(struct AglMaterialBase *self);

struct MaterialView *__11AglMaterial(struct MaterialView *self)
{
    __15AglMaterialBase((struct AglMaterialBase *)self);
    self->vtable = D_FE_10E038;
    return self;
}
