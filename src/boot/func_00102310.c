/* func_00102310 -- 448 bytes.
 *
 * A function of the boot executable at 0x00102310; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the background object to the VIF1 packet: starts VU program 4, selects
 * its texture, uploads the matrix made of the two global angles and the global
 * position, with the drawing constants in the w column, and a grey colour,
 * starts the program and then refers to every chunk of vertex data of the list
 * at D_0023DEF0. The executable also sets the matrix of the first rotation to
 * the unit matrix before the rotation overwrites it.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Vif1Packet Vif1Packet;

typedef union Word
{
    int i;
    float f;
} Word;

typedef struct Vector
{
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
    Word w;                             /* 0x0C */
} __attribute__((aligned(16))) Vector;

typedef struct Matrix
{
    Vector row[4];                      /* 0x00 */
} Matrix;

typedef struct Texture
{
    int unk_00;
    int size;                           /* 0x04 */
    int unk_08;
    int width;                          /* 0x0C */
    int height;                         /* 0x10 */
    unsigned short buffer_width;        /* 0x14 */
    unsigned short unk_16;
    unsigned char format;               /* 0x18 */
    char pad_19[0xF];
    unsigned long tex0;                 /* 0x28 */
    unsigned long tex1;                 /* 0x30 */
    char pad_38[8];
} Texture;

typedef struct PacketChunk
{
    unsigned int count;                 /* 0x00: quadwords, 0 ends the list */
    void *address;                      /* 0x04 */
} PacketChunk;

typedef union Color
{
    int channel[4];
    u128 all;
} Color;

extern float D_001AAC10;
extern float D_001AAC14;
extern float D_001AAC18;
extern float D_001AAC1C;
extern float D_001AAC20;
extern Texture D_001A9E50;
extern PacketChunk D_0023DEF0[];
extern void func_00179998(Matrix *out);
extern void func_00179C50(Matrix *out, Matrix *in, float angle);
extern void func_00179A68(Matrix *out, Matrix *in, float angle);
extern void func_00101BF8(void *self, Vif1Packet *packet, unsigned int index);
extern void func_00101E70(Vif1Packet *packet, unsigned long tex0, unsigned long tex1, unsigned long test);
extern void func_001789F8(Vif1Packet *packet, unsigned int option);
extern void func_00178A50(Vif1Packet *packet, void *address, unsigned int count,
                          unsigned int code0, unsigned int code1, unsigned int option);
extern void func_00178E58(Vif1Packet *packet, int code);
extern void func_00178E70(Vif1Packet *packet, unsigned int data);
extern void func_00178BB0(Vif1Packet *packet, unsigned int address, unsigned int command,
                          unsigned int cycle_length, unsigned int write_length);
extern void func_00178F48(Vif1Packet *packet, void *data, unsigned int count);
extern void func_00178C40(Vif1Packet *packet);
extern void func_00178EC8(Vif1Packet *packet, u128 data);

void func_00102310(void *self, Vif1Packet *packet)
{
    Matrix unit;
    Matrix world;
    Matrix turned;
    Color color;
    PacketChunk *chunk;

    func_00179998(&unit);
    func_00179998(&turned);
    func_00179C50(&turned, &unit, D_001AAC20);
    func_00179A68(&world, &turned, D_001AAC1C);
    world.row[3].x = D_001AAC10;
    world.row[3].y = D_001AAC14;
    world.row[3].z = D_001AAC18;
    func_00101BF8(self, packet, 4);
    func_00101E70(packet, D_001A9E50.tex0, D_001A9E50.tex1, 0x51001);
    world.row[0].w.i = 0;
    world.row[2].w.f = 1.0f;
    world.row[3].w.i = 128;
    color.channel[0] = 128;
    color.channel[1] = 128;
    color.channel[2] = 128;
    color.channel[3] = 128;
    func_001789F8(packet, 0);
    func_00178BB0(packet, 0x8000, 0x6C, 4, 4);
    func_00178F48(packet, &world, 4);
    func_00178EC8(packet, color.all);
    func_00178C40(packet);
    func_00178E70(packet, 0x14000004);
    func_00178E70(packet, 0x17000000);
    for (chunk = D_0023DEF0; chunk->count != 0; chunk++) {
        func_00178A50(packet, chunk->address, chunk->count, 0, 0, 0);
        func_001789F8(packet, 0);
        func_00178E58(packet, 0x13000000);
        func_00178E58(packet, 0);
    }
}
