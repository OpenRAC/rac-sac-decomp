/* Initialize the object and its observed fields. */

struct Object {
    unsigned char reserved0[0xC];
    const void *fieldC;
};

extern const unsigned char D_FE_10E360[];
extern void * __19AglRenderTargetBaseP10AglTexture(void *, void *);

struct Object *__15AglRenderTargetP10AglTexture(struct Object *self, void *value1)
{
    __19AglRenderTargetBaseP10AglTexture(self, value1);
    self->fieldC = D_FE_10E360;
    return self;
}
