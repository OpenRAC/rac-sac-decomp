/* Look up the description selected by the document's error field. */

struct TiXmlDocument {
    unsigned char prefix[0x24];
    unsigned int error;
};

extern const char *const D_FE_0F0090[];

const char *ErrorDesc__C13TiXmlDocument(const struct TiXmlDocument *document)
{
    return D_FE_0F0090[(document->error & 0x3FCU) >> 2];
}
