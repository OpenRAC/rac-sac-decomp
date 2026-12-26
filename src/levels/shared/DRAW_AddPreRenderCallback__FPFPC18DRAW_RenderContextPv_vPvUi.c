/* DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a callback, with its argument and its priority, to the list that runs before the
 * rendering. The call has no effect when the list is full.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef void (*DRAW_RenderCallback)(const DRAW_RenderContext *context, void *data);

typedef struct PreRenderCallback {
    DRAW_RenderCallback callback;           /* 0x00 */
    unsigned int priority;                  /* 0x04 */
    void *data;                             /* 0x08 */
} PreRenderCallback;

typedef struct DrawState {
    char pad_000[0x1C0];
    PreRenderCallback preRender[0x80];      /* 0x1C0 */
    int nPreRender;                         /* 0x7C0 */
} DrawState;

extern DrawState D_FE_00140CB0;

void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(DRAW_RenderCallback callback, void *data, unsigned int priority)
{
    if (D_FE_00140CB0.nPreRender < 0x80) {
        PreRenderCallback *entry = &D_FE_00140CB0.preRender[D_FE_00140CB0.nPreRender];

        entry->callback = callback;
        entry->data = data;
        entry->priority = priority;
        D_FE_00140CB0.nPreRender++;
    }
}
