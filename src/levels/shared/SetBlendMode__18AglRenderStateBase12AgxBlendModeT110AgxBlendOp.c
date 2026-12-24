/* SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enables blending and stores the source factor, the destination factor and
 * the blend operation in the render state.
 */

typedef struct AglRenderStateBase {
    unsigned long blendEnable : 1;      /* 0x00 */
    unsigned long srcBlend : 16;
    unsigned long unk_11 : 15;
    unsigned long blendOp : 16;         /* 0x04 */
    unsigned long dstBlend : 16;        /* 0x06 */
} AglRenderStateBase;

void SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(AglRenderStateBase *self, int src,
                                                                    int dst, int op)
{
    self->blendEnable = 1;
    self->srcBlend = src;
    self->blendOp = op;
    self->dstBlend = dst;
}
