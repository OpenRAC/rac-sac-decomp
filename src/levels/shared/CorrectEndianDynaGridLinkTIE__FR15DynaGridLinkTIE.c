/* CorrectEndianDynaGridLinkTIE__FR15DynaGridLinkTIE -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fixes the byte order of a grid link: its 16-bit index, then its pointer.
 */

typedef struct DynaGridLinkTIE {
    unsigned short index;           /* 0x00 */
    void *object;                   /* 0x04 */
} DynaGridLinkTIE;

extern void ApeEndianSwap__H1Zv_RPX01_v(void **pointer);

static __inline__ void SwapShort(unsigned short *value)
{
    unsigned char *bytes = (unsigned char *)value;
    unsigned char high = bytes[0];
    unsigned char low = bytes[1];

    *value = (high << 8) | low;
}

void CorrectEndianDynaGridLinkTIE__FR15DynaGridLinkTIE(DynaGridLinkTIE *link)
{
    SwapShort(&link->index);
    ApeEndianSwap__H1Zv_RPX01_v(&link->object);
}
