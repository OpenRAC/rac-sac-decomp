/* SetPass2BlendMode__15AglMaterialBaseQ218AglRenderStateBase9BlendMode -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the blend mode of the second pass of a material.
 */

typedef struct AglRenderState {
    int words[12];
} AglRenderState;

typedef struct AglMaterialBase {
    char pad0[0x58];
    AglRenderState state;
    unsigned long pass2Blend : 4;
    unsigned long flags : 60;
} AglMaterialBase;

extern void SetPass2ALPHA__14AglRenderStateUi(AglRenderState *state, unsigned int alpha);

static __inline__ void SetBlendAlpha(AglRenderState *state, unsigned int mode)
{
    unsigned long alpha;

    switch (mode) {
    case 0:
    case 1:
    default:
        alpha = 0x8000000064;
        break;
    case 2:
        alpha = 0x44;
        break;
    case 3:
        alpha = 0x48;
        break;
    case 4:
        alpha = 0x42;
        break;
    }
    SetPass2ALPHA__14AglRenderStateUi(state, alpha);
}

void SetPass2BlendMode__15AglMaterialBaseQ218AglRenderStateBase9BlendMode(AglMaterialBase *material, unsigned int mode)
{
    material->pass2Blend = mode;
    SetBlendAlpha(&material->state, mode);
}
