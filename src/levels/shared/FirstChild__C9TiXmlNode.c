/* FirstChild__C9TiXmlNode -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first child of this node in a binary document, wrapped in a
 * scratch element of the document, or null when it has no children.
 */

typedef struct TiXmlBinNode {
    unsigned int hash;                      /* 0x00 */
    char pad_04[8];
    unsigned short numChildren;             /* 0x0C */
    struct TiXmlBinNode **children;         /* 0x10 */
} TiXmlBinNode;

typedef struct TiXmlBinBuffer {
    char pad_00[0x10];
    unsigned short numChildren;             /* 0x10 */
    TiXmlBinNode *children[1];              /* 0x14 */
} TiXmlBinBuffer;

typedef struct TiXmlNode {
    char pad_00[4];
    int type;                               /* 0x04 */
    char pad_08[8];
    struct TiXmlNode *parent;               /* 0x10 */
    unsigned int hash;                      /* 0x14 */
    unsigned int isBinary : 1;              /* 0x18 */
    unsigned int unk_bits : 7;
    unsigned int depth : 8;                 /* 0x19 */
    unsigned int index : 16;                /* 0x1A */
    TiXmlBinNode *binParent;                /* 0x1C */
} TiXmlNode;

typedef struct TiXmlElement {
    char pad_00[4];
    TiXmlNode node;                         /* 0x04 */
} TiXmlElement;

typedef struct TiXmlDocument {
    char pad_00[4];
    TiXmlNode node;                         /* 0x04 */
    char pad_24[0xC];
    TiXmlBinBuffer *binary;                 /* 0x30 */
} TiXmlDocument;

extern TiXmlElement *GetDummyElement__13TiXmlDocumentUi(TiXmlDocument *self, unsigned int slot);

/* The node is the second base of the document and of the element. */
static __inline__ TiXmlDocument *NodeToDocument(TiXmlNode *node)
{
    return node ? (TiXmlDocument *)((char *)node - 4) : 0;
}

static __inline__ TiXmlNode *ElementToNode(TiXmlElement *element)
{
    return element ? &element->node : 0;
}

TiXmlNode *FirstChild__C9TiXmlNode(const TiXmlNode *self)
{
    TiXmlNode *parent;
    TiXmlDocument *document;
    TiXmlBinNode *binNode;
    TiXmlBinNode **children;
    TiXmlBinNode *child;
    TiXmlElement *element;
    unsigned int count;
    unsigned int depth;

    if (self->isBinary) {
        binNode = 0;
        if (self->binParent == 0 && self->type == 0)
            parent = (TiXmlNode *)self;
        else
            parent = self->parent;
        document = NodeToDocument(parent);
        if (self->binParent) {
            binNode = self->binParent->children[self->index];
            depth = self->depth + 1;
            children = binNode->children;
            count = binNode->numChildren;
        } else {
            TiXmlBinBuffer *binary = document->binary;

            if (self->type == 0) {
                children = binary->children;
                count = binary->numChildren;
                depth = 0;
            } else {
                binNode = binary->children[self->index];
                depth = 1;
                children = binNode->children;
                count = binNode->numChildren;
            }
        }
        if (count != 0) {
            child = children[0];
            element = GetDummyElement__13TiXmlDocumentUi(document, depth);
            element->node.isBinary = 1;
            element->node.depth = depth;
            element->node.index = 0;
            element->node.binParent = binNode;
            element->node.hash = child->hash;
            element->node.parent = parent;
            return ElementToNode(element);
        }
    }
    return 0;
}
