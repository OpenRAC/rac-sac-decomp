/* _$_13TiXmlDocument -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys an XML document: frees its binary buffer, destroys the scratch elements and the
 * node part, then releases the memory when asked to. The logging flag it asks for on the
 * way is not used, as in the original. The original also tests the address of the element
 * array against null, although it lies inside the object.
 */

typedef struct TiXmlVirtual {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(void *self, int flags); /* 0x04 */
} TiXmlVirtual;

typedef struct TiXmlNode {
    const TiXmlVirtual *vtable;     /* 0x00 */
    char pad_04[0x1C];
} TiXmlNode;

typedef struct TiXmlElement {
    int unk_00;                     /* 0x00 */
    TiXmlNode node;                 /* 0x04 */
} TiXmlElement;

typedef struct TiXmlDocument {
    int unk_00;                     /* 0x000 */
    TiXmlNode node;                 /* 0x004 */
    char pad_24[0x0C];
    void *binBuffer;                /* 0x030 */
    char fileName[0x80];            /* 0x034 */
    unsigned char dummyNext[16];    /* 0x0B4 */
    TiXmlElement dummyElements[64]; /* 0x0C4 */
} TiXmlDocument;

typedef struct ApeMemStack ApeMemStack;

extern const TiXmlVirtual _vt$13TiXmlDocument[];

extern ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void Free__11ApeMemStackPv(ApeMemStack *self, void *block);
extern unsigned char GetLogging__13TiXmlDocument(void);
extern void _$_9TiXmlNode(TiXmlNode *self, int flags);
extern void BucketFree__6ApeMemPvUi(void *block, unsigned int size);

static __inline__ void DestroyNode(TiXmlNode *node)
{
    const TiXmlVirtual *destructor = &node->vtable[1];

    destructor->func((char *)node + destructor->delta, 0);
}

static __inline__ void DestroyElements(TiXmlElement *elements, int count)
{
    if (elements != 0) {
        TiXmlElement *element = elements + count;

        while (elements != element) {
            element--;
            DestroyNode(&element->node);
        }
    }
}

void _$_13TiXmlDocument(TiXmlDocument *self, int flags)
{
    self->node.vtable = _vt$13TiXmlDocument;
    if (self->binBuffer != 0) {
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), self->binBuffer);
    }
    GetLogging__13TiXmlDocument();
    DestroyElements(self->dummyElements, 64);
    _$_9TiXmlNode(&self->node, 0);
    if (flags & 1) {
        BucketFree__6ApeMemPvUi(self, sizeof(TiXmlDocument));
    }
}
