/* Configure material state for this shader's microcode. */

struct AglShader;
struct AglMaterial;

extern void SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(
    struct AglShader *self, struct AglMaterial *material, int microcode);

void BeginMaterial__Q215Shader_SAC_Prop18AglShader_SAC_PropP11AglMaterial(struct AglShader *self, struct AglMaterial *material)
{
    SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(self, material, 3);
}
