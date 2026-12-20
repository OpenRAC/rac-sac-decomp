/* FirstChildElement__C9TiXmlNodePCc -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the sibling chain starting at the first child that matches the
 * given name and returns the first node whose virtual element probe
 * succeeds, or null when the chain is exhausted.
 */

struct TiXmlNodeVT {
    unsigned char pad_00[0x18];                       /* 0x00 */
    short thisOffset;                                 /* 0x18 */
    unsigned char pad_1A[0x2];                        /* 0x1A */
    void *(*fn1C)(void *self);                        /* 0x1C */
};

struct TiXmlNode {
    struct TiXmlNodeVT *vt;                           /* 0x00 */
};

extern struct TiXmlNode *FirstChild__C9TiXmlNodePCc(const struct TiXmlNode *self,
                                                    const char *value);
extern struct TiXmlNode *NextSibling__C9TiXmlNodePCc(const struct TiXmlNode *self,
                                                     const char *value);

void *FirstChildElement__C9TiXmlNodePCc(const struct TiXmlNode *self, const char *value)
{
    struct TiXmlNode *node;

    node = FirstChild__C9TiXmlNodePCc(self, value);
    while (node) {
        if (node->vt->fn1C((char *)node + node->vt->thisOffset))
            return node->vt->fn1C((char *)node + node->vt->thisOffset);
        node = NextSibling__C9TiXmlNodePCc(node, value);
    }
    return 0;
}
