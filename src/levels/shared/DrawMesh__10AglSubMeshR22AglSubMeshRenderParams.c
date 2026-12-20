/* DrawMesh__10AglSubMeshR22AglSubMeshRenderParams -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a sub-mesh: when the render parameters name an active sub-level
 * block, the first use logs a one-time message, then the vertex buffer is
 * bound and the primitive is drawn.
 */

struct AglSubMeshRenderParamsInner {
    unsigned char pad_00[0x40];  /* 0x00 */
    int f40;                     /* 0x40 */
};

struct AglSubMeshRenderParams {
    unsigned char pad_00[0x40];  /* 0x00 */
    struct AglSubMeshRenderParamsInner *f40;   /* 0x40 */
};

struct AglSubMesh {
    unsigned char pad_00[0x18];  /* 0x00 */
    unsigned char buffer18[0x18];/* 0x18 AgxBuffer */
    unsigned char pad_30[0x04];  /* 0x30 */
};

extern signed char D_FE_00226510;
extern char D_FE_00129BB8[];
extern char D_FE_0012BF20[];
extern char D_FE_0012BF90[];
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(void *buffer, void *decl, unsigned int a, unsigned int b);
extern void DrawPrimitive__10AglSubMesh(struct AglSubMesh *self);

void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(struct AglSubMesh *self, struct AglSubMeshRenderParams *params)
{
    if (params->f40->f40 != 0) {
        if (D_FE_00226510 == 0) {
            D_FE_00226510 = 1;
            Printf__6ApeLogPCce(D_FE_00129BB8, D_FE_0012BF20, 0x55, D_FE_0012BF90);
        }
    }
    agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(self->buffer18, *(void **)((unsigned char *)self + 0x30), 0, 0);
    DrawPrimitive__10AglSubMesh(self);
}
