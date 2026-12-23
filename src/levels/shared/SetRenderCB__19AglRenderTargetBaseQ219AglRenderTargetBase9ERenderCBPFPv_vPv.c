/* SetRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCBPFPv_vPv -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs a render callback and its user data in the given callback slot.
 */

typedef struct AglRenderTargetBase {
    char pad_00[0xE8];
    void (*renderCB[2])(void *);    /* 0xE8 */
    void *renderCBData[2];          /* 0xF0 */
} AglRenderTargetBase;

void SetRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCBPFPv_vPv(
    AglRenderTargetBase *self, int which, void (*callback)(void *), void *data)
{
    self->renderCB[which] = callback;
    self->renderCBData[which] = data;
}
