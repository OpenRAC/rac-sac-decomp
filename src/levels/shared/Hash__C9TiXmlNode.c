/* Read the cached hash when the hash flag is set. */

struct TiXmlNode {
    unsigned char prefix[0x14];
    unsigned int hash;
    unsigned int flags;
};

unsigned int Hash__C9TiXmlNode(const struct TiXmlNode *node)
{
    if (node->flags & 1)
        return node->hash;
    return 0;
}
