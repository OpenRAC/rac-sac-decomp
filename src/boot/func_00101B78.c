/* func_00101B78 -- 128 bytes.
 *
 * A function of the boot executable at 0x00101B78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds one VU1 upload to the VIF1 packet: a new DMA tag, a FLUSHA and a NOP
 * code, then 84 words unpacked to VU address 988 from the block that the
 * object points to at 0x290.
 */

typedef struct Vif1Packet Vif1Packet;

typedef struct Scene
{
    char pad_000[0x290];
    unsigned int *unk_290;              /* 0x290 */
} Scene;

extern void func_001789F8(Vif1Packet *packet, unsigned int option);
extern void func_00178E58(Vif1Packet *packet, int code);
extern void func_00178BB0(Vif1Packet *packet, unsigned int address, unsigned int command,
                          unsigned int cycle_length, unsigned int write_length);
extern void func_00178E88(Vif1Packet *packet, unsigned int *data, unsigned int count);
extern void func_00178C40(Vif1Packet *packet);

void func_00101B78(Scene *self, Vif1Packet *packet)
{
    func_001789F8(packet, 0);
    func_00178E58(packet, 0x13000000);
    func_00178E58(packet, 0);
    func_00178BB0(packet, 988, 0x6C, 4, 4);
    func_00178E88(packet, self->unk_290, 84);
    func_00178C40(packet);
}
