/* func_00193890 -- 172 bytes.
 *
 * A function of the boot executable at 0x00193890; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prints a formatted text with interrupts disabled. Two command handlers
 * follow: the first stores a value in the software register that the packet
 * names, the second stores the address of the other processor's buffer.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/kprintf.c,
 * src/boot/func_01ED3460.c and src/boot/func_01ED3480.c.
 */

typedef void *va_list;
#define va_start(AP, LASTARG) \
    (AP = ((va_list) __builtin_next_arg(LASTARG) - 0x38))

extern int func_0019A4F0(void);
extern int func_0019A540(void);
typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_00192910(FormatOutput, void *, unsigned int, const char *, void *);
extern int func_001936A8(void *context, unsigned int *remaining, int ch);

void func_00193890(const char *fmt, ...) {
    va_list ap;
    int ctx;
    int was;

    ctx = 0;
    was = func_0019A4F0();
    va_start(ap, fmt);
    func_00192910(func_001936A8, &ctx, 0xFFFFFFFFu, fmt, ap);
    if (was != 0) func_0019A540();
}

typedef struct {
    unsigned int header[4];
    int index;                  /* 0x10 */
    unsigned int value;         /* 0x14 */
} SifRegisterPacket;

typedef struct {
    unsigned int header[4];
    unsigned int value;         /* 0x10 */
} SifBufferPacket;

typedef struct {
    void *packet;
    void *unk_04;
    unsigned int remote_buffer; /* 0x08 */
    unsigned char pad_0C[0x10];
    unsigned int *registers;    /* 0x1C */
} SifCommandState;

void func_00193910(SifRegisterPacket *packet, SifCommandState *state)
{
    state->registers[packet->index] = packet->value;
}

void func_00193930(SifBufferPacket *packet, SifCommandState *state)
{
    state->remote_buffer = packet->value;
}
