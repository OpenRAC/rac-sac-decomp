/* Configure material state for this shader's microcode. */

struct AglShader;
struct AglMaterial;

extern void SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(
    struct AglShader *self, struct AglMaterial *material, int microcode);

void BeginMaterial__Q217Shader_SAC_EnvMap20AglShader_SAC_EnvMapP11AglMaterial(struct AglShader *self, struct AglMaterial *material)
{
    SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(self, material, 6);
}
