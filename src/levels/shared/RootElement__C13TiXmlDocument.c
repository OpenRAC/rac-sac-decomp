struct TiXmlNode;
struct TiXmlElement;

struct TiXmlDocument {
    unsigned char reserved[4];
    unsigned char node;
};

extern struct TiXmlElement *FirstChildElement__C9TiXmlNode(const struct TiXmlNode *node);

struct TiXmlElement *RootElement__C13TiXmlDocument(const struct TiXmlDocument *document)
{
    return FirstChildElement__C9TiXmlNode((const struct TiXmlNode *)&document->node);
}
