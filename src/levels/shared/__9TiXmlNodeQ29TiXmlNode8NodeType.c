/* __9TiXmlNodeQ29TiXmlNode8NodeType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a document node of the given type: installs the node vtable,
 * clears the cursor, stores the type and zeroes the node's link and flag fields.
 * Returns the node.
 */

struct TiXmlCursor {
    int row;
    int column;
};

struct TiXmlNode {
    const void *vtable;             /* 0x00 */
    int type;                       /* 0x04 */
    struct TiXmlCursor cursor;      /* 0x08 */
    int link_10;                    /* 0x10 */
    int link_14;                    /* 0x14 */
    int flags_18;                   /* 0x18 (bytes 0x19 and 0x1A are cleared below) */
    int link_1C;                    /* 0x1C */
};

extern unsigned char _vt$9TiXmlNode[];
extern void Clear__11TiXmlCursor(struct TiXmlCursor *cursor);

struct TiXmlNode *__9TiXmlNodeQ29TiXmlNode8NodeType(struct TiXmlNode *self, int type)
{
    self->vtable = _vt$9TiXmlNode;
    Clear__11TiXmlCursor(&self->cursor);
    self->type = type;
    self->link_10 = 0;
    self->flags_18 = self->flags_18 & -2;
    self->link_14 = 0;
    self->link_1C = 0;
    ((unsigned char *)&self->flags_18)[1] = 0;
    ((unsigned short *)&self->flags_18)[1] = 0;
    return self;
}
