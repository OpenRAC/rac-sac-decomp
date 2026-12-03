/* Configure material state for this shader's microcode. */

struct AglShader;
struct AglMaterial;

extern void SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(
    struct AglShader *self, struct AglMaterial *material, int microcode);

void BeginMaterial__Q214Shader_Diffuse17AglShader_DiffuseP11AglMaterial(struct AglShader *self, struct AglMaterial *material)
{
    SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(self, material, 2);
}
