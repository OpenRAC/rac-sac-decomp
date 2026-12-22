/* SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the blend factors of a render state from one of the common blend modes.
 */

typedef struct AglRenderStateBase {
    unsigned long blendEnable : 1;
    unsigned long flags : 63;
} AglRenderStateBase;

extern void SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(AglRenderStateBase *state, int source, int dest, int op);

void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(AglRenderStateBase *state, unsigned int mode)
{
    switch (mode) {
    case 0:
        SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(state, 1, 0, 0);
        state->blendEnable = 0;
        break;
    case 1:
        SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(state, 1, 0, 0);
        break;
    case 2:
        SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(state, 4, 5, 0);
        break;
    case 3:
        SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(state, 4, 1, 0);
        break;
    case 4:
        SetBlendMode__18AglRenderStateBase12AgxBlendModeT110AgxBlendOp(state, 4, 1, 2);
        break;
    }
}
