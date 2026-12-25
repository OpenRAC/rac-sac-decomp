/* func_001024D0 -- 320 bytes.
 *
 * A function of the boot executable at 0x001024D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the model to the VIF1 packet: starts VU program 5, selects its texture,
 * uploads the given matrix with the drawing constants in the w column, starts
 * the program and then refers to every chunk of vertex data of the list at
 * D_0023DEE0.
 */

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

extern Texture D_001A3EC0;
extern PacketChunk D_0023DEE0[];
extern void func_001797F0(Matrix *out, Matrix *in);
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

void func_001024D0(void *self, Vif1Packet *packet, Matrix *matrix)
{
    Matrix local;
    PacketChunk *chunk;

    func_001797F0(&local, matrix);
    func_00101BF8(self, packet, 5);
    func_00101E70(packet, D_001A3EC0.tex0, D_001A3EC0.tex1, 0x50002);
    local.row[0].w.i = 1;
    local.row[2].w.f = 1.0f;
    local.row[3].w.i = 128;
    func_001789F8(packet, 0);
    func_00178BB0(packet, 0x8000, 0x6C, 4, 4);
    func_00178F48(packet, &local, 4);
    func_00178C40(packet);
    func_00178E70(packet, 0x14000004);
    func_00178E70(packet, 0x17000000);
    for (chunk = D_0023DEE0; chunk->count != 0; chunk++) {
        func_00178A50(packet, chunk->address, chunk->count, 0, 0, 0);
        func_001789F8(packet, 0);
        func_00178E58(packet, 0x13000000);
        func_00178E58(packet, 0);
    }
}
