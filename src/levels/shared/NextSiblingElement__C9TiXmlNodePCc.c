/* NextSiblingElement__C9TiXmlNodePCc -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the following siblings of a TiXml node and returns the first one
 * that answers the element test through its virtual table, or 0 if none does.
 */

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void *(*func)(void *self);  /* 0x4 */
};

typedef struct TiXmlVtable {
    struct VtblEntry entries[8];
} TiXmlVtable;

typedef struct TiXmlNode {
    TiXmlVtable *vtable;        /* 0x00 */
} TiXmlNode;

extern const TiXmlNode *NextSibling__C9TiXmlNodePCc(const TiXmlNode *self, const char *name);

const void *NextSiblingElement__C9TiXmlNodePCc(const TiXmlNode *self, const char *name)
{
    const TiXmlNode *node = NextSibling__C9TiXmlNodePCc(self, name);

    while (node != 0) {
        if (node->vtable->entries[3].func((char *)node + node->vtable->entries[3].delta)) {
            return node->vtable->entries[3].func((char *)node + node->vtable->entries[3].delta);
        }
        node = NextSibling__C9TiXmlNodePCc(node, name);
    }
    return 0;
}
