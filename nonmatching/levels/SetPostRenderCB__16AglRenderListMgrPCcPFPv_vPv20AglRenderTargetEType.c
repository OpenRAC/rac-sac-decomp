/* SetPostRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType -- 84 bytes. FE.REL 0x07A2B8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 2 of 21 words differ.
 * In the prologue, retail saves the second saved register before copying
 * the name argument (the second parameter) into the first saved register,
 * and the attempt does the copy first. Prologue scheduling.
 *
 * Looks up a named render layer and, if found, installs a post-render
 * callback in the layer's callback slot.
 *
 * Reopen by declaring the trailing enum parameter that the mangled name
 * records (the attempt currently has only four parameters), and with the
 * callback slot offset reached through a typed struct field.
 */
struct AglRenderListMgr;

extern void *FindLayer__16AglRenderListMgrPCc(struct AglRenderListMgr *self, const char *name);
extern void Set__Q214AglIRenderList8CallbackPFPv_vPv20AglRenderTargetEType(void *cb, const char *name,
                                                                          void (*fn)(void *), void *data);

void SetPostRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType(struct AglRenderListMgr *self,
                                                                         const char *name,
                                                                         void (*fn)(void *), void *data)
{
    char *layer;

    layer = FindLayer__16AglRenderListMgrPCc(self, name);
    if (layer != 0) {
        Set__Q214AglIRenderList8CallbackPFPv_vPv20AglRenderTargetEType(layer + 0x1C, name, fn, data);
    }
}
