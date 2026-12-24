/* __17AglShadowMeshBase -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: starts the shadow mesh with no source mesh, buffers or faces.
 */

typedef struct AglShadowMeshBase {
    void *subMesh;                  /* 0x0000 */
    char pad_0004[0x8004];
    unsigned short unk_8008;        /* 0x8008 */
    char pad_800A[2];
    void *positions;                /* 0x800C */
    void *skinnedPositions;         /* 0x8010 */
    void *faces;                    /* 0x8014 */
    unsigned short numFaces;        /* 0x8018 */
    unsigned short numVertices;     /* 0x801A */
} AglShadowMeshBase;

AglShadowMeshBase *__17AglShadowMeshBase(AglShadowMeshBase *self)
{
    self->subMesh = 0;
    self->unk_8008 = 0;
    self->positions = 0;
    self->faces = 0;
    self->skinnedPositions = 0;
    self->numFaces = 0;
    self->numVertices = 0;
    return self;
}
