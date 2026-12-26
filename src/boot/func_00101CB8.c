/* func_00101CB8 -- 204 bytes.
 *
 * Draws the scene: builds a packet for the vector unit from the state, the
 * matrices, the lights and the models, stops at a breakpoint when it is larger
 * than its buffer, sends it and waits until the drawing is done.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Vif1Packet {
    unsigned int *current;
    unsigned int *base;
    unsigned int *dmaTag;
    unsigned int *vifCode;
    unsigned int numLen;
    unsigned long *gifTag;
} Vif1Packet;

extern void *D_00206104;
extern void func_001011F8(void);
extern void func_00101938(void *self, Vif1Packet *packet);
extern void func_00101B78(void *self, Vif1Packet *packet);
extern void func_00102310(void *self, Vif1Packet *packet);
extern void func_001024D0(void *self, Vif1Packet *packet, void *matrix);
extern void func_00177990(void *channel, unsigned int address);
extern void func_00178968(Vif1Packet *packet, void *buffer);
extern void func_00178978(Vif1Packet *packet);
extern unsigned int *func_00178988(Vif1Packet *packet);
extern unsigned int func_001789E0(Vif1Packet *packet);
extern void func_00178B58(Vif1Packet *packet, unsigned int option);
extern void func_00190FE0(int mode);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

void func_00101CB8(void *self, void *matrix)
{
    Vif1Packet packet;
    u128 buffer[96];

    func_00178968(&packet, buffer);
    func_00178978(&packet);
    func_00101938(self, &packet);
    func_00101B78(self, &packet);
    func_00102310(self, &packet);
    func_001024D0(self, &packet, matrix);
    func_00178B58(&packet, 0);
    func_00178988(&packet);
    if (func_001789E0(&packet) >= 96) EeBreak();
    func_00190FE0(0);
    func_00177990(D_00206104, (unsigned int)packet.base & 0x0FFFFFFF);
    func_001011F8();
}
