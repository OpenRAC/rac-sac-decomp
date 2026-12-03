/* Configure material state for this shader's microcode. */

struct AglShader;
struct AglMaterial;

extern void SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(
    struct AglShader *self, struct AglMaterial *material, int microcode);

void BeginMaterial__Q219Shader_SAC_FastProp22AglShader_SAC_FastPropP11AglMaterial(struct AglShader *self, struct AglMaterial *material)
{
    SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(self, material, 4);
}
