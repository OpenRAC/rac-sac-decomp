/* Forward the operation to the existing handler. */

extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(int, int);

void RenderMesh__Q216Shader_Primitive14AglShader_PrimR22AglSubMeshRenderParams(unsigned long long argument1, int argument2)
{
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(*(int *)(argument2 + 0x40), argument2);
}
