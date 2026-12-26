/* func_00101BF8 -- 188 bytes.
 *
 * Adds the display list of one part of the model to a packet: a call of the
 * list, then the codes that wait for the drawing to end and set the two buffers
 * of the vector unit. A number above 8 stops at a breakpoint.
 */

typedef struct Packet Packet;

typedef struct Part {
    void *list;
    int base;
    int offset;
    int unk_0C;
} Part;

extern Part D_001AAB80[];
extern void func_00178AE8(Packet *packet, void *address, unsigned int option);
extern void func_001789F8(Packet *packet, unsigned int option);
extern void func_00178E58(Packet *packet, int code);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

void func_00101BF8(void *self, Packet *packet, unsigned int index)
{
    void *list;
    int base;
    int offset;

    if (index > 8) EeBreak();
    list = D_001AAB80[index].list;
    base = D_001AAB80[index].base;
    offset = D_001AAB80[index].offset;
    func_00178AE8(packet, list, 0);
    func_00178E58(packet, 0x13000000);
    func_00178E58(packet, 0);
    func_001789F8(packet, 0);
    func_00178E58(packet, 0x13000000);
    func_00178E58(packet, base | 0x03000000);
    func_00178E58(packet, offset | 0x02000000);
}
