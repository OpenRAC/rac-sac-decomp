/* __14AglVtxDeclBaseUiUi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of a vertex declaration: allocates room for its elements and
 * the end marker, and keeps the hash.
 */

typedef struct AgxVertexElement {
    int usage;                      /* 0x00 */
    int type;                       /* 0x04 */
    unsigned char offset;           /* 0x08 */
    unsigned char usageIndex;       /* 0x09 */
} AgxVertexElement;

typedef struct AglVtxDeclBase {
    AgxVertexElement *elements;     /* 0x00 */
    unsigned int hash;              /* 0x04 */
} AglVtxDeclBase;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

AglVtxDeclBase *__14AglVtxDeclBaseUiUi(AglVtxDeclBase *self, unsigned int count, unsigned int hash)
{
    self->elements = _Alloc__6ApeMemUi10ApeMemPooli((count + 1) * sizeof(AgxVertexElement), 0, 16);
    self->hash = hash;
    return self;
}
