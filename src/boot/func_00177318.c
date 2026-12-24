/* func_00177318 -- 260 bytes.
 *
 * A function of the boot executable at 0x00177318; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a six-register packet that clears a rectangle: an always-pass depth
 * test, the sprite primitive, the clear colour, the two corners with their
 * depth, and the depth test chosen by the caller (0 selects always pass).
 * Returns 6, the number of register writes.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceGsSetDefClear.c.
 */

typedef struct {
    unsigned long testa;
    unsigned long testa_address;
    unsigned long prim;
    unsigned long prim_address;
    unsigned long rgbaq;
    unsigned long rgbaq_address;
    unsigned long xyz2a;
    unsigned long xyz2a_address;
    unsigned long xyz2b;
    unsigned long xyz2b_address;
    unsigned long testb;
    unsigned long testb_address;
} GsClear;

#define SET_XYZ(x, y, z) ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define SET_RGBAQ(r, g, b, a, q) ((unsigned long)(r) | ((unsigned long)(g) << 8) | ((unsigned long)(b) << 16) | ((unsigned long)(a) << 24) | ((unsigned long)(q) << 32))
#define SET_TEST(zte, ztst) (((unsigned long)(zte) << 16) | ((unsigned long)(ztst) << 17))

int func_00177318(GsClear *packet, short ztest, short x, short y,
                     short width, short height, unsigned char red,
                     unsigned char green, unsigned char blue,
                     unsigned char alpha, unsigned int z)
{
    packet->testa_address = 0x47;
    packet->testa = SET_TEST(1, 1);
    packet->prim_address = 0;
    packet->prim = 6;
    packet->rgbaq_address = 1;
    packet->rgbaq = SET_RGBAQ(red, green, blue, alpha, 0x3F800000);
    packet->xyz2a_address = 5;
    packet->xyz2a = SET_XYZ(x << 4, y << 4, z);
    packet->xyz2b_address = 5;
    packet->xyz2b = SET_XYZ((x + width) << 4, (y + height) << 4, z);
    packet->testb_address = 0x47;
    if (ztest != 0)
        packet->testb = SET_TEST(1, ztest & 3);
    else
        packet->testb = SET_TEST(1, 1);
    __builtin_rac5_sync();
    return 6;
}
