/* Initialize__10AglPrimMgr -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the two built-in vertex declarations and creates the primitive command
 * buffer with the configured sizes, or the default ones.
 */

typedef struct AgxVertexElement {
    int usage;                      /* 0x00 */
    int format;                     /* 0x04 */
    unsigned char offset;           /* 0x08 */
} AgxVertexElement;

typedef struct AglVertexDecl {
    const AgxVertexElement *elements;   /* 0x00 */
    unsigned int stride : 15;           /* 0x04 */
    unsigned int isStatic : 1;
    unsigned char numElements;          /* 0x06 */
} AglVertexDecl;

typedef struct AglGlobals {
    char pad_00[0x58];
    int primMaxCommands;            /* 0x58 */
    int primBufferSize;             /* 0x5C */
} AglGlobals;

struct AglPrimCmndBuf;

extern AglGlobals gaglGlobals;
extern AglVertexDecl D_FE_002264E0;
extern AglVertexDecl D_FE_002264E8;
extern const AgxVertexElement D_FE_00108E20[];
extern const AgxVertexElement D_FE_00108DF0[];
extern struct AglPrimCmndBuf *_10AglPrimMgr$s_pCmndBuf;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern struct AglPrimCmndBuf *__14AglPrimCmndBufUiUs(void *self, unsigned int size, unsigned short maxCommands);

static __inline__ void InitDecl(AglVertexDecl *self, const AgxVertexElement *elements, unsigned int stride)
{
    const AgxVertexElement *element;

    self->elements = elements;
    self->stride = stride;
    self->isStatic = 1;
    self->numElements = 0;
    for (element = elements; element->format != 0x12; element++)
        self->numElements++;
}

int Initialize__10AglPrimMgr(void)
{
    int size;
    int maxCommands;

    InitDecl(&D_FE_002264E0, D_FE_00108E20, 0x18);
    InitDecl(&D_FE_002264E8, D_FE_00108DF0, 0x18);
    if (gaglGlobals.primBufferSize)
        size = gaglGlobals.primBufferSize >= 0 ? gaglGlobals.primBufferSize : 0;
    else
        size = 0x20000;
    if (gaglGlobals.primMaxCommands)
        maxCommands = gaglGlobals.primMaxCommands >= 0 ? gaglGlobals.primMaxCommands : 0;
    else
        maxCommands = 0x6000;
    _10AglPrimMgr$s_pCmndBuf =
        __14AglPrimCmndBufUiUs(_Alloc__6ApeMemUi10ApeMemPooli(0x90, 0, 0x10), size, maxCommands);
    return 1;
}
