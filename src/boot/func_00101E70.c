/* func_00101E70 -- 304 bytes.
 *
 * A function of the boot executable at 0x00101E70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds a block of GS register writes to the VIF1 packet that selects a texture:
 * flushes the texture cache, sets the primitive attributes, blending, the given
 * pixel test, the clamping mode and the given TEX0 and TEX1 values.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Vif1Packet Vif1Packet;

typedef union GifTag
{
    unsigned long word[2];
    u128 all;
} GifTag;

extern void func_001789F8(Vif1Packet *packet, unsigned int option);
extern void func_00178E58(Vif1Packet *packet, int code);
extern void func_00178DD8(Vif1Packet *packet, unsigned int boundary, unsigned int position);
extern void func_00178C90(Vif1Packet *packet, unsigned int stall);
extern void func_00178D18(Vif1Packet *packet, u128 tag);
extern void func_00178F18(Vif1Packet *packet, unsigned int address, unsigned long data);
extern void func_00178D30(Vif1Packet *packet);
extern void func_00178CE8(Vif1Packet *packet);

void func_00101E70(Vif1Packet *packet, unsigned long tex0, unsigned long tex1, unsigned long test)
{
    GifTag tag;

    tag.word[0] = 0x1000000000008000L;
    tag.word[1] = 14;
    func_001789F8(packet, 0);
    func_00178DD8(packet, 2, 3);
    func_00178C90(packet, 0);
    func_00178D18(packet, tag.all);
    func_00178F18(packet, 0x3F, 1);
    func_00178F18(packet, 0x1A, 0);
    func_00178F18(packet, 0x1B, 0x5C);
    func_00178F18(packet, 0x42, 0x8000000064L);
    func_00178F18(packet, 0x47, test);
    func_00178F18(packet, 0x08, 0);
    func_00178F18(packet, 0x06, tex0);
    func_00178F18(packet, 0x14, tex1);
    func_00178D30(packet);
    func_00178CE8(packet);
    func_00178E58(packet, 0x13000000);
}
