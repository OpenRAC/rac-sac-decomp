/* AddMesh__14AglIRenderListR22AglSubMeshRenderParamsUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a submesh to the render list under the last sort key. The unit also
 * holds the function that follows, which compares the sort keys of two entries.
 */

typedef struct AglSubMeshRenderParams AglSubMeshRenderParams;

typedef struct AglRenderListEntry {
    unsigned int sortKey;                   /* 0x00 */
    AglSubMeshRenderParams *params;         /* 0x04 */
} AglRenderListEntry;

typedef struct AglIRenderList {
    AglRenderListEntry *first;              /* 0x00 */
    AglRenderListEntry *end;                /* 0x04 */
} AglIRenderList;

void AddMesh__14AglIRenderListR22AglSubMeshRenderParamsUi(AglIRenderList *self, AglSubMeshRenderParams *params, unsigned int pass)
{
    self->end->sortKey = 0xFFFFFFFF;
    self->end->params = params;
    self->end++;
}

int func_FE_079A40(const AglRenderListEntry *a, const AglRenderListEntry *b)
{
    return a->sortKey - b->sortKey;
}
