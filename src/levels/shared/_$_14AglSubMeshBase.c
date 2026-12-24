/* _$_14AglSubMeshBase -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the sub-mesh: restores the sub-mesh vtable, frees both
 * embedded buffers, releases the weight storage, frees the auxiliary block
 * when present, frees the buffers again, destroys the material reference,
 * then runs the base-object destructor.
 */

struct AglSubMeshBase {
    char pad_00[0x0C];          /* 0x00 */
    void *vtbl;                 /* 0x0C */
    char matRef[0x04];          /* 0x10 ApeTRefPtr<AglMaterial> */
    char pad_14[0x04];          /* 0x14 */
    char vertexBuffer[8];       /* 0x18 AgxBuffer */
    unsigned int field20;       /* 0x20 */
    char indexBuffer[8];        /* 0x24 AgxBuffer */
    char pad_2C[0x14];          /* 0x2C */
    void *auxBlock;             /* 0x40 */
};

extern void *_vt$14AglSubMeshBase[];
extern void Free__9AgxBuffer(void *buffer);
extern void ReleaseWeights__14AglSubMeshBase(void *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);
extern void _$_t10ApeTRefPtr1Z11AglMaterial(void *self, int in_charge);
extern void _$_10ApeBaseObj(void *self, int in_charge);

void _$_14AglSubMeshBase(void *self, int in_charge)
{
    struct AglSubMeshBase *mesh;

    mesh = (struct AglSubMeshBase *)self;
    mesh->vtbl = _vt$14AglSubMeshBase;
    Free__9AgxBuffer(mesh->vertexBuffer);
    Free__9AgxBuffer(mesh->indexBuffer);
    ReleaseWeights__14AglSubMeshBase(self);
    if (mesh->auxBlock) {
        _Free__6ApeMemPv10ApeMemPool(mesh->auxBlock, 0);
        mesh->auxBlock = 0;
    }
    Free__9AgxBuffer(mesh->indexBuffer);
    Free__9AgxBuffer(mesh->vertexBuffer);
    _$_t10ApeTRefPtr1Z11AglMaterial(mesh->matRef, 2);
    _$_10ApeBaseObj(self, in_charge);
}
