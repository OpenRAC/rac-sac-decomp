/* LoadInfIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the bone influences of the vertices of a sub-mesh, either packed or with
 * 16-bit weights that are cut to bytes, and keeps at most three per vertex.
 */

typedef struct CReader CReader;
typedef struct ApeMemStack ApeMemStack;

/* Influences of a vertex in the file, with wide weights. */
typedef struct WideWeights {
    unsigned char bones[4];         /* 0x00 */
    unsigned short weights[4];      /* 0x04 */
} WideWeights;

typedef struct VertexWeights {
    unsigned char bones[4];         /* 0x00 */
    unsigned char weights[4];       /* 0x04 */
} VertexWeights;

typedef struct AglSubMesh {
    char pad_00[0x20];
    unsigned int numVertices;       /* 0x20 */
    char pad_24[0x10];
    VertexWeights *weights;         /* 0x34 */
} AglSubMesh;

extern AglSubMesh *ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void CreateWeights__14AglSubMeshBase(AglSubMesh *self);
extern void ReduceInfluences__14AglSubMeshBasei(AglSubMesh *self, int count);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const CReader *self);
extern unsigned int Read__Q23IFF7CReaderPvUi(CReader *self, void *data, unsigned int size);
extern ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(ApeMemStack *self, unsigned int size);
extern void Free__11ApeMemStackPv(ApeMemStack *self, void *block);

int LoadInfIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    AglSubMesh *mesh = ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(object, 2);
    unsigned int size;

    CreateWeights__14AglSubMeshBase(mesh);
    size = GetChunkSize__CQ23IFF7CReader(reader);
    if (size == mesh->numVertices * sizeof(WideWeights)) {
        WideWeights *wide = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
        WideWeights *in;
        VertexWeights *out;
        unsigned int i;
        unsigned int j;

        Read__Q23IFF7CReaderPvUi(reader, wide, size);
        in = wide;
        out = mesh->weights;
        for (i = 0; i < mesh->numVertices; i++) {
            for (j = 0; j < 4; j++) {
                out->bones[j] = in->bones[j];
                out->weights[j] = in->weights[j] >> 8;
            }
            in++;
            out++;
        }
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), wide);
    } else if (size == mesh->numVertices * sizeof(VertexWeights)) {
        Read__Q23IFF7CReaderPvUi(reader, mesh->weights, size);
    }
    ReduceInfluences__14AglSubMeshBasei(mesh, 3);
    return 1;
}
