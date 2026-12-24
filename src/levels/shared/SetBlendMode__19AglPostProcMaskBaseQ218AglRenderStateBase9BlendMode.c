/* SetBlendMode__19AglPostProcMaskBaseQ218AglRenderStateBase9BlendMode -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the source and destination blend of the mask to 1 for mode 3; the other
 * modes leave them as they are.
 */

typedef struct AglPostProcMaskBase {
    char pad_00[0x30];
    int blendSource;                        /* 0x30 */
    int blendDest;                          /* 0x34 */
} AglPostProcMaskBase;

void SetBlendMode__19AglPostProcMaskBaseQ218AglRenderStateBase9BlendMode(AglPostProcMaskBase *self, int mode)
{
    if (mode == 3) {
        self->blendSource = 1;
        self->blendDest = 1;
    }
}
