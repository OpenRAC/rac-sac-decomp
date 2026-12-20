/* GetDocument__C9TiXmlNode -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the owning document for a node: a flagged node reports its parent
 * (adjusted back one word), otherwise the first ancestor whose virtual
 * probe succeeds is asked for the document.
 */

struct TiXmlNodeVT {
    unsigned char pad_00[0x10];                       /* 0x00 */
    short thisOffset;                                 /* 0x10 */
    unsigned char pad_12[0x2];                        /* 0x12 */
    void *(*fn14)(void *self);                        /* 0x14 */
};

struct TiXmlNode {
    struct TiXmlNodeVT *vt;                           /* 0x00 */
    unsigned char pad_04[0x0C];                       /* 0x04 */
    struct TiXmlNode *parent;                         /* 0x10 */
    unsigned int hash;                                /* 0x14 */
    unsigned int flags;                               /* 0x18 */
};

void *GetDocument__C9TiXmlNode(const struct TiXmlNode *self)
{
    const struct TiXmlNode *node;

    if (self->flags & 1)
        return self->parent ? (char *)self->parent - 4 : 0;
    for (node = self; node; node = node->parent) {
        if (node->vt->fn14((char *)node + node->vt->thisOffset))
            return node->vt->fn14((char *)node + node->vt->thisOffset);
    }
    return 0;
}
