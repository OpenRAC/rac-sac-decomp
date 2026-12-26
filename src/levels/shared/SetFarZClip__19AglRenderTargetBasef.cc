/* SetFarZClip__19AglRenderTargetBasef -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the far clip distance, limited to 10 .. 5000, and marks the projection
 * of the render target as changed.
 */

typedef struct AglRenderTargetBase {
    char pad_00[0x30];
    unsigned long dirty;                    /* 0x30 */
    float nearZ;                            /* 0x38 */
    float farZ;                             /* 0x3C */
} AglRenderTargetBase;

extern "C" void SetFarZClip__19AglRenderTargetBasef(AglRenderTargetBase *self, float farZ)
{
    self->dirty |= 0x10000;
    farZ = farZ <? 5000.0f;
    farZ = farZ >? 10.0f;
    self->farZ = farZ;
}
