/* Serialize__Q218Shader_SAC_LitProp28AglShaderProfile_SAC_LitPropP11AglMaterialRQ33IFF8Material6Header -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Serializes the material's render state for the SAC lit shader profile
 * unless the material header flags it, then always reports success.
 */

typedef struct MaterialHeader {
    unsigned char pad_00[0x38];  /* 0x00 */
    unsigned char flag38;        /* 0x38 */
} MaterialHeader;

typedef struct AglMaterial {
    unsigned char pad_00[0x58];  /* 0x00 */
    unsigned char renderState[1]; /* 0x58: render state block */
} AglMaterial;

extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(void *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(void *state);
extern void SetPass2ALPHA__14AglRenderStateUi(void *state, unsigned int value);

int Serialize__Q218Shader_SAC_LitProp28AglShaderProfile_SAC_LitPropP11AglMaterialRQ33IFF8Material6Header(void *self, AglMaterial *material, MaterialHeader *header)
{
    void *state;
    unsigned int alpha;

    if (header->flag38 == 0) {
        unsigned long long mode = 0x44;

        state = material->renderState;
        SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, 2);
        alpha = GetPass2ALPHA__C14AglRenderState(state);
        *(unsigned long long *)((unsigned char *)state + 0x10) = mode;
        SetPass2ALPHA__14AglRenderStateUi(state, alpha);
    }
    return 1;
}
