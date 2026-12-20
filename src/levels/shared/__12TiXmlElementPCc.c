/* __12TiXmlElementPCc -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an element node: runs the base node constructor as an element
 * type, installs the element vtable and returns the new object.
 */

typedef struct TiXmlElementObject {
    unsigned char pad_00[4];
    void *vtbl;                 /* 0x04 */
} TiXmlElementObject;

extern void __9TiXmlNodeQ29TiXmlNode8NodeType(void *node, int type);
extern char _vt$12TiXmlElement[];

void *__12TiXmlElementPCc(void *self, const char *value)
{
    TiXmlElementObject *e;

    e = (TiXmlElementObject *)self;
    __9TiXmlNodeQ29TiXmlNode8NodeType(&e->vtbl, 1);
    e->vtbl = _vt$12TiXmlElement;
    return self;
}
