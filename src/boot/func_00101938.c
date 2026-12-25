/* func_00101938 -- 576 bytes.
 *
 * A function of the boot executable at 0x00101938; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the constants of the loading screen to the VIF1 packet: at VU
 * address 1010 three GIF tags, a block of six quadwords and three
 * vectors, two of them scaled by 128, and at 962 and 975 one more GIF tag.
 * The first parameter is not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Vif1Packet Vif1Packet;

typedef union GifTag
{
    unsigned long word[2];
    u128 all;
} GifTag;

typedef struct Vector
{
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
    float w;                            /* 0x0C */
} __attribute__((aligned(16))) Vector;

extern Vector D_001AAB50;
extern Vector D_001AAB60;
extern Vector D_001AAB70;
extern void func_001789F8(Vif1Packet *packet, unsigned int option);
extern void func_00178E58(Vif1Packet *packet, int code);
extern void func_00178BB0(Vif1Packet *packet, unsigned int address, unsigned int command,
                          unsigned int cycle_length, unsigned int write_length);
extern void func_00178EC8(Vif1Packet *packet, u128 data);
extern void func_00178F48(Vif1Packet *packet, void *data, unsigned int count);
extern void func_00178C40(Vif1Packet *packet);

void func_00101938(void *self, Vif1Packet *packet)
{
    GifTag strip;
    GifTag set;
    GifTag set_end;
    GifTag none;
    unsigned long state[12] __attribute__((aligned(16)));
    Vector vector[3];

    strip.word[0] = 0x302EC00000008000L;
    strip.word[1] = 0x512;
    set.word[0] = 0x1000000000008000L;
    set.word[1] = 15;
    set_end.word[0] = 0x1000000000008001L;
    set_end.word[1] = 14;
    none.word[0] = 0;
    none.word[1] = 15;
    state[0] = 0x2000000000008001L;
    state[1] = 0xEE;
    state[2] = 0x5C;
    state[3] = 0x1B;
    state[4] = 0;
    state[5] = 0x16;
    state[6] = 0x2000000000008001L;
    state[7] = 0xEE;
    state[8] = 0x25C;
    state[9] = 0x1B;
    state[10] = 0;
    state[11] = 0x17;
    vector[0].x = D_001AAB50.x * 128.0f;
    vector[0].y = D_001AAB50.y * 128.0f;
    vector[0].z = D_001AAB50.z * 128.0f;
    vector[0].w = 0.0f;
    vector[1].x = D_001AAB60.x * 128.0f;
    vector[1].y = D_001AAB60.y * 128.0f;
    vector[1].z = D_001AAB60.z * 128.0f;
    vector[1].w = 0.0f;
    vector[2].x = D_001AAB70.x;
    vector[2].y = D_001AAB70.y;
    vector[2].z = D_001AAB70.z;
    vector[2].w = 0.0f;

    func_001789F8(packet, 0);
    func_00178E58(packet, 0x13000000);
    func_00178E58(packet, 0);
    func_00178BB0(packet, 1010, 0x6C, 4, 4);
    func_00178EC8(packet, set.all);
    func_00178EC8(packet, set_end.all);
    func_00178EC8(packet, none.all);
    func_00178F48(packet, state, 6);
    func_00178F48(packet, vector, 3);
    func_00178C40(packet);
    func_00178BB0(packet, 962, 0x6C, 4, 4);
    func_00178EC8(packet, strip.all);
    func_00178C40(packet);
    func_00178BB0(packet, 975, 0x6C, 4, 4);
    func_00178EC8(packet, strip.all);
    func_00178C40(packet);
}
