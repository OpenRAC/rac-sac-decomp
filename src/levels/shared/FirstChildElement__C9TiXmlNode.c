/* FirstChildElement__C9TiXmlNode -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first child node that converts to an element, walking the
 * sibling chain and asking each node through its virtual ToElement hook.
 */

struct TiXmlNode;

struct TiXmlNodeVTable {
    char pad_00[0x18];
    short this_delta;                                   /* 0x18 */
    void *(*to_element)(struct TiXmlNode *self);        /* 0x1C */
};

struct TiXmlNode {
    const struct TiXmlNodeVTable *vtable;               /* 0x00 */
};

extern struct TiXmlNode *FirstChild__C9TiXmlNode(const struct TiXmlNode *self);
extern struct TiXmlNode *NextSibling__C9TiXmlNode(const struct TiXmlNode *self);

void *FirstChildElement__C9TiXmlNode(const struct TiXmlNode *self)
{
    struct TiXmlNode *node;

    node = FirstChild__C9TiXmlNode(self);
    while (node != 0) {
        if (node->vtable->to_element((struct TiXmlNode *)((char *)node + node->vtable->this_delta)) != 0) {
            return node->vtable->to_element((struct TiXmlNode *)((char *)node + node->vtable->this_delta));
        }
        node = NextSibling__C9TiXmlNode(node);
    }
    return 0;
}
