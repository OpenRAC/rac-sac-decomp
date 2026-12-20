/* Serialize__Q219Shader_SAC_FastProp29AglShaderProfile_SAC_FastPropP11AglMaterialRQ33IFF8Material6Header -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the material value from the IFF material header (the default is -1
 * when the header flag is clear), stores it in the material's data block,
 * which is allocated on first use, and sets the blend and pass-2 alpha state
 * of the material's render state.
 */

struct AglShaderProfile_SAC_FastProp;

struct AglRenderState {
    char pad_00[0x10];
    long long word10;               /* 0x10 */
};

struct AglMaterial {
    char pad_00[0x58];
    struct AglRenderState renderState;  /* 0x58 */
    char pad_xx[0x8C - 0x58 - sizeof(struct AglRenderState)];
    int *data8C;                    /* 0x8C */
};

struct IFF8Material6Header {
    char pad_00[0x54];
    unsigned char flag54;           /* 0x54 */
    int value58;                    /* 0x58 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(struct AglRenderState *self, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const struct AglRenderState *self);
extern void SetPass2ALPHA__14AglRenderStateUi(struct AglRenderState *self, unsigned int value);

int Serialize__Q219Shader_SAC_FastProp29AglShaderProfile_SAC_FastPropP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile_SAC_FastProp *self, struct AglMaterial *material, struct IFF8Material6Header *header)
{
    struct AglRenderState *state;
    unsigned int alpha;
    long long word;
    unsigned int value = 0xFFFFFFFF;

    if (header->flag54) {
        value = header->value58;
    }
    if (material->data8C == 0) {
        material->data8C = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 0x10);
    }
    *material->data8C = value;
    state = &material->renderState;
    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, 2);
    word = 0x44;
    alpha = GetPass2ALPHA__C14AglRenderState(state);
    state->word10 = word;
    SetPass2ALPHA__14AglRenderStateUi(state, alpha);
    return 1;
}
