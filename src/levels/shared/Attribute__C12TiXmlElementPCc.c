/* Attribute__C12TiXmlElementPCc -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the text of the named attribute of a binary XML element, or null when the element has
 * no such attribute. An attribute that is stored as another type gives a warning and null.
 */

typedef struct TiXmlBinAttr {
    unsigned int hash;                      /* 0x00 */
    const char *value;                      /* 0x04 */
} TiXmlBinAttr;

typedef struct TiXmlBinNode {
    unsigned int hash;                      /* 0x00 */
    char pad_04[8];
    unsigned short numChildren;             /* 0x0C */
    unsigned short numAttrs;                /* 0x0E */
    struct TiXmlBinNode **children;         /* 0x10 */
    TiXmlBinAttr *attrs;                    /* 0x14 */
    unsigned int attrTypes[1];              /* 0x18, four bits per attribute */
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

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

static __inline__ unsigned int HashName(const char *name)
{
    return name ? GenerateHash32__7ApeHashPCc(name) : 0;
}

/* The node is the second base of the document. */
static __inline__ TiXmlDocument *NodeToDocument(TiXmlNode *node)
{
    char *base = (char *)node;

    if (base) {
        return (TiXmlDocument *)(base -= 4);
    }
    return 0;
}

static __inline__ int GetAttrType(const TiXmlBinNode *node, unsigned int i)
{
    return (node->attrTypes[i >> 3] >> ((i & 7) * 4)) & 0xF;
}

extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char D_FE_00112660[];

const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name)
{
    if (self->node.isBinary) {
        unsigned int hash = HashName(name);
        const TiXmlBinNode *node;
        const TiXmlBinAttr *attr;
        unsigned int i;

        if (self->node.binParent) {
            node = self->node.binParent->children[self->node.index];
        } else {
            node = NodeToDocument(self->node.parent)->binary->children[self->node.index];
        }
        attr = node->attrs;

        for (i = 0; i < node->numAttrs; i++, attr++) {
            if (attr->hash == hash) {
                if (GetAttrType(node, i) == 0) {
                    return attr->value;
                }
                Warn__6ApeLogPCce(D_FE_00112660, name);
                return 0;
            }
        }
    }
    return 0;
}
