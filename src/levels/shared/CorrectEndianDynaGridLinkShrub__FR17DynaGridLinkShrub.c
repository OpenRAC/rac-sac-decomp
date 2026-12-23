/* CorrectEndianDynaGridLinkShrub__FR17DynaGridLinkShrub -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fixes the byte order of a grid link: its 16-bit index, then its pointer.
 */

typedef struct DynaGridLinkShrub {
    unsigned short index;           /* 0x00 */
    void *object;                   /* 0x04 */
} DynaGridLinkShrub;

extern void ApeEndianSwap__H1Zv_RPX01_v(void **pointer);

static __inline__ void SwapShort(unsigned short *value)
{
    unsigned char *bytes = (unsigned char *)value;
    unsigned char high = bytes[0];
    unsigned char low = bytes[1];

    *value = (high << 8) | low;
}

void CorrectEndianDynaGridLinkShrub__FR17DynaGridLinkShrub(DynaGridLinkShrub *link)
{
    SwapShort(&link->index);
    ApeEndianSwap__H1Zv_RPX01_v(&link->object);
}
