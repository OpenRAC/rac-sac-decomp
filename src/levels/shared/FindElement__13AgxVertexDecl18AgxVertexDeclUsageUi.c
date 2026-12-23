/* FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the element with this usage and usage index, or returns null.
 */

typedef struct AgxVertexElement {
    int usage;                      /* 0x00 */
    int type;                       /* 0x04 */
    unsigned char offset;           /* 0x08 */
    unsigned char usageIndex;       /* 0x09 */
} AgxVertexElement;

/* The type that ends the element list. */
#define AGX_TYPE_END 0x12

typedef struct AgxVertexDecl {
    AgxVertexElement *elements;     /* 0x00 */
} AgxVertexDecl;

static __inline__ int IsEnd(const AgxVertexElement *element)
{
    return element->type == AGX_TYPE_END;
}

AgxVertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(AgxVertexDecl *self, int usage, unsigned int usageIndex)
{
    AgxVertexElement *element;

    for (element = self->elements; !IsEnd(element); element++) {
        if (element->usage == usage && element->usageIndex == usageIndex) {
            return element;
        }
    }
    return 0;
}
