/* SetPostRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds a render list by name and sets the callback that runs after it is
 * drawn, together with its context and render target.
 */

typedef void (*RenderCallback)(void *context);

typedef struct Callback {
    RenderCallback function;                /* 0x00 */
    void *context;                          /* 0x04 */
    int target;                             /* 0x08 */
} Callback;

typedef struct AglIRenderList {
    char pad_00[0x10];
    Callback preRender;                     /* 0x10 */
    Callback postRender;                    /* 0x1C */
} AglIRenderList;

extern AglIRenderList *FindLayer__16AglRenderListMgrPCc(const char *name);
extern void Set__Q214AglIRenderList8CallbackPFPv_vPv20AglRenderTargetEType(
    Callback *callback, RenderCallback function, void *context, int target);

void SetPostRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType(
    const char *name, RenderCallback function, void *context, int target)
{
    AglIRenderList *list = FindLayer__16AglRenderListMgrPCc(name);

    if (list != 0)
        Set__Q214AglIRenderList8CallbackPFPv_vPv20AglRenderTargetEType(&list->postRender, function, context, target);
}
