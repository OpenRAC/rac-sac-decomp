/* GenerateHash32__7ApeHashPCc -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the hash of a string without a difference between lower and upper case.
 */

extern unsigned int Strlen__9ApeStringPCc(const char *s);

static __inline__ unsigned int AddChar(unsigned int hash, const char *s)
{
    return hash * 31 + (*s >= 'a' && *s <= 'z' ? *s - 0x20 : *s);
}

unsigned int GenerateHash32__7ApeHashPCc(const char *s)
{
    unsigned int hash;
    unsigned int length;
    unsigned int i;

    if (s == 0) {
        return 0;
    }
    hash = 0;
    length = Strlen__9ApeStringPCc(s);
    for (i = 0; i < length; i++) {
        hash = AddChar(hash, &s[i]);
    }
    return hash;
}
