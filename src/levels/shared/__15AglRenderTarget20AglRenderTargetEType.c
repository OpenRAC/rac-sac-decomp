struct AglRenderTarget {
    unsigned char reserved[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10E360[];
extern void __19AglRenderTargetBase20AglRenderTargetEType(void *object, int type);

struct AglRenderTarget *__15AglRenderTarget20AglRenderTargetEType(struct AglRenderTarget *object, int type)
{
    __19AglRenderTargetBase20AglRenderTargetEType(object, type);
    object->vtable = D_FE_10E360;
    return object;
}
