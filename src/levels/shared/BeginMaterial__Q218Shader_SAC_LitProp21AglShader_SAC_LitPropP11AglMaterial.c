/* Configure material state for this shader's microcode. */

struct AglShader;
struct AglMaterial;

extern void SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(
    struct AglShader *self, struct AglMaterial *material, int microcode);

void BeginMaterial__Q218Shader_SAC_LitProp21AglShader_SAC_LitPropP11AglMaterial(struct AglShader *self, struct AglMaterial *material)
{
    SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(self, material, 5);
}
