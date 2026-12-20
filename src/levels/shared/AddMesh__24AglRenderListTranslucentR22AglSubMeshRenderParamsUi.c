/* AddMesh__24AglRenderListTranslucentR22AglSubMeshRenderParamsUi -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a translucent sub-mesh to the render list. The sort key is derived
 * from the mesh's transformed depth and a signed layer byte taken from the
 * priority argument.
 */

typedef struct AVec3 {
    float x;
    float y;
    float z;
} AVec3;

typedef struct AglRenderListTranslucent AglRenderListTranslucent;
typedef struct AglSubMeshRenderParams AglSubMeshRenderParams;

extern char D_FE_00225740[];
extern void Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *out, void *src, void *mtx);
extern void AddMesh__14AglIRenderListR22AglSubMeshRenderParamsG20AglRenderListSortKey(
    void *self, AglSubMeshRenderParams *params, unsigned int sortKey);

void AddMesh__24AglRenderListTranslucentR22AglSubMeshRenderParamsUi(AglRenderListTranslucent *self,
                                                                   AglSubMeshRenderParams *params,
                                                                   unsigned int priority)
{
    AVec3 pos;
    int layer;
    int key;

    Mul__5AVec3RC5AVec3RC4AMtx(&pos, (char *)params + 0x30, D_FE_00225740);

    layer = ((int)(priority << 16)) >> 24;
    key = (int)((pos.z + (float)layer * 0.1f - 50.0f) * -1000.0f);

    AddMesh__14AglIRenderListR22AglSubMeshRenderParamsG20AglRenderListSortKey(
        self, params, 0xFFFFFF - key);
}
