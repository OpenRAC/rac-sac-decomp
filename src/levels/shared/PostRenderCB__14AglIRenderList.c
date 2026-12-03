/* Call the render list's post-render callback. */

typedef void (*RenderCallback)(void *context);

struct RenderListCallback {
    RenderCallback function;
    void *context;
    int target;
};

struct AglIRenderList {
    unsigned char prefix[0x10];
    struct RenderListCallback preRender;
    struct RenderListCallback postRender;
};

extern void Call__Q214AglIRenderList8Callback(struct RenderListCallback *callback);

void PostRenderCB__14AglIRenderList(struct AglIRenderList *list)
{
    Call__Q214AglIRenderList8Callback(&list->postRender);
}
