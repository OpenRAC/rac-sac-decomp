/* Create__17AglPrimMeshCustomP11AglMaterial12EAglMeshPrimUiUiP16AgxVertexElementUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a custom mesh from a vertex element list, which is wrapped in a
 * temporary vertex declaration.
 */

#define FORMAT_END 0x12

struct AglMaterial;

typedef struct AgxVertexElement {
    int usage;                  /* 0x00 */
    int format;                 /* 0x04 */
    unsigned char offset;       /* 0x08 */
    unsigned char field_09;     /* 0x09 */
} AgxVertexElement;

typedef struct AgxVertexDecl {
    const AgxVertexElement *elements; /* 0x00 */
    unsigned int stride : 15;   /* 0x04 */
    unsigned int isCustom : 1;
    unsigned char count;        /* 0x06 */
} AgxVertexDecl;

extern void *Create__17AglPrimMeshCustomP11AglMaterial12EAglMeshPrimUiUiR13AgxVertexDecl(
    struct AglMaterial *material, int prim, unsigned int numVertices, unsigned int numIndices, const AgxVertexDecl *decl);

static __inline__ void ConstructDecl(AgxVertexDecl *decl, const AgxVertexElement *elements, unsigned int stride)
{
    const AgxVertexElement *element;

    decl->elements = elements;
    decl->stride = stride;
    decl->isCustom = 1;
    decl->count = 0;
    for (element = elements; element->format != FORMAT_END; element++)
        decl->count++;
}

void *Create__17AglPrimMeshCustomP11AglMaterial12EAglMeshPrimUiUiP16AgxVertexElementUi(
    struct AglMaterial *material, int prim, unsigned int numVertices, unsigned int numIndices,
    AgxVertexElement *elements, unsigned int stride)
{
    AgxVertexDecl decl;

    ConstructDecl(&decl, elements, stride);
    return Create__17AglPrimMeshCustomP11AglMaterial12EAglMeshPrimUiUiR13AgxVertexDecl(material, prim, numVertices,
                                                                                      numIndices, &decl);
}
