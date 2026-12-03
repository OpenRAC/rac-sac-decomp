/* Set the post-render callback. */

typedef void (*RenderCallback)(void *context);

struct Callback {
    RenderCallback function;
    void *context;
    int target;
};

struct AglIRenderList {
    unsigned char prefix[0x10];
    struct Callback preRender;
    struct Callback postRender;
};

extern void Set__Q214AglIRenderList8CallbackPFPv_vPv20AglRenderTargetEType(
    struct Callback *callback, RenderCallback function, void *context, int target);

void SetPostRenderCB__14AglIRenderListPFPv_vPv20AglRenderTargetEType(
    struct AglIRenderList *list, RenderCallback function, void *context, int target)
{
    Set__Q214AglIRenderList8CallbackPFPv_vPv20AglRenderTargetEType(
        &list->postRender, function, context, target);
}
