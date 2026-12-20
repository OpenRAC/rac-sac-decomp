/* LoadFile__13TiXmlDocument13TiXmlEncoding -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the document from the file named by the document's own value.
 */

struct TiXmlNode;

struct TiXmlDocument {
    unsigned char reserved[4];
    unsigned char node;             /* 0x4: TiXmlNode part */
};

extern const char *Value__C9TiXmlNode(const struct TiXmlNode *node);
extern int LoadFile__13TiXmlDocumentPCc13TiXmlEncoding(struct TiXmlDocument *self,
                                                        const char *filename, int encoding);

int LoadFile__13TiXmlDocument13TiXmlEncoding(struct TiXmlDocument *self, int encoding)
{
    return LoadFile__13TiXmlDocumentPCc13TiXmlEncoding(
        self, Value__C9TiXmlNode((const struct TiXmlNode *)&self->node), encoding);
}
