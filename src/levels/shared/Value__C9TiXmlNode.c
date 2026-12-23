/* Value__C9TiXmlNode -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the text kept by the document object of a document node, or null for
 * the other node types.
 */

struct TiXmlNode;

typedef struct TiXmlDocument {
    char pad_00[0x34];
    char value[1];                  /* 0x34 */
} TiXmlDocument;

typedef struct TiXmlNodeVT {
    char pad_00[0x10];
    short toDocumentDelta;          /* 0x10 */
    short toDocumentIndex;          /* 0x12 */
    const TiXmlDocument *(*toDocument)(const void *self); /* 0x14 */
} TiXmlNodeVT;

typedef struct TiXmlNode {
    TiXmlNodeVT *vt;                /* 0x00 */
    int type;                       /* 0x04 */
} TiXmlNode;

const char *Value__C9TiXmlNode(const TiXmlNode *self)
{
    if (self->type == 0) {
        return self->vt->toDocument((const char *)self + self->vt->toDocumentDelta)->value;
    }
    return 0;
}
