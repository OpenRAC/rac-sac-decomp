/* func_L01_041360 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a mesh to the list and works out where its vertices, triangles and
 * triangle flags lie in the data block.
 */

typedef struct MeshHeader {
    int vertexCount;   /* 0x0 */
    int triangleCount; /* 0x4 */
} MeshHeader;

typedef struct MeshVertex {
    float x, y, z;
} MeshVertex;

typedef struct MeshTriangle {
    char pad_00[0x30];
} MeshTriangle;

typedef struct Mesh {
    MeshHeader *header; /* 0x00 */
    char *vertices;     /* 0x04 */
    char *triangles;    /* 0x08 */
    char *flags;        /* 0x0C */
    char *end;          /* 0x10 */
} Mesh;

typedef struct MeshCount {
    int value;
} MeshCount;

extern Mesh *D_L01_0031C588;
extern MeshCount D_L01_0031C58C;

void func_L01_041360(MeshHeader *header, char *data)
{
    Mesh *mesh = &D_L01_0031C588[D_L01_0031C58C.value];

    mesh->header = header;
    mesh->vertices = data;
    data += header->vertexCount * sizeof(MeshVertex);
    mesh->triangles = data;
    data += header->triangleCount * sizeof(MeshTriangle);
    mesh->flags = data;
    data += header->triangleCount * 3;
    mesh->end = data;
    D_L01_0031C58C.value++;
}
