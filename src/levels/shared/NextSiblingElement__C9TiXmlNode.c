/* NextSiblingElement__C9TiXmlNode -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the following siblings and returns the first one that reports itself
 * as an element through its virtual ToElement entry, or null when none does.
 */

struct TiXmlNode;

struct TiXmlVtable {
    unsigned char pad_00[0x18];             /* 0x00 */
    short adjust;                           /* 0x18 this adjustment */
    void *(*fn)(void *self);                /* 0x1C virtual ToElement */
};

struct TiXmlNode {
    const struct TiXmlVtable *vtable;       /* 0x00 */
};

extern struct TiXmlNode *NextSibling__C9TiXmlNode(const struct TiXmlNode *self);

void *NextSiblingElement__C9TiXmlNode(const struct TiXmlNode *self)
{
    struct TiXmlNode *node;

    node = NextSibling__C9TiXmlNode(self);
    while (node != 0) {
        if (node->vtable->fn((char *)node + node->vtable->adjust) != 0) {
            return node->vtable->fn((char *)node + node->vtable->adjust);
        }
        node = NextSibling__C9TiXmlNode(node);
    }
    return 0;
}
