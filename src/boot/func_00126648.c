/* func_00126648 -- 444 bytes.
 *
 * A function of the boot executable at 0x00126648; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts a sound callback at the head of the list of its channel with
 * interrupts disabled and marks it active. When the list was empty before,
 * it repeats command 4 with the enable flag and the channel handle until the
 * send succeeds. Before each try it waits until the interrupt handler has set
 * the ready word. Returns 1, or 0 when the link is closed, no function is set
 * or the channel has no handle. The state, the links, the ready word and the
 * handler flag are volatile because the reply handler changes them at
 * interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPRegisterSoundCallback.c.
 */
struct RadSoundCallback {
    int fields00[3];
    volatile int state;
    unsigned int channel;
    int (*callback)(struct RadSoundCallback *);
    struct RadSoundCallback *volatile prev;
    struct RadSoundCallback *volatile next;
};

struct RadSoundPacket {
    unsigned int header[3];
    int command;
    unsigned int channel;
    int enabled;
    int handle;
};

extern int D_001B7900;
extern volatile int D_001B7908;
extern struct RadSoundPacket D_00288A00;
extern unsigned int D_00288BA0;
extern volatile int D_00288BAC;
extern struct RadSoundCallback D_00288C48[2];
extern struct RadSoundCallback D_00288C88[2];
extern int D_00288F88[2];
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00193FF8(int command, void *packet, int packet_size, int source, int destination, int size);
extern int func_00194038(int command, void *packet, int packet_size, int source, int destination, int size);

static __inline__ int SendSoundCommand(unsigned int channel, int enabled, int handle)
{
    for (;;) {
        if (D_00288BAC != 0)
            break;
    }
    D_00288A00.command = 4;
    D_00288A00.channel = channel;
    D_00288A00.enabled = enabled;
    D_00288A00.handle = handle;
    return (D_001B7908 ? func_00194038 : func_00193FF8)(D_00288BA0, &D_00288A00, sizeof(D_00288A00), 0, 0, 0);
}

int func_00126648(struct RadSoundCallback *callback)
{
    int old;
    int was_empty;

    if (D_001B7900 && callback->callback && D_00288F88[callback->channel]) {
        old = func_0019A4F0();
        was_empty = D_00288C48[callback->channel].next == &D_00288C88[callback->channel];
        callback->state = 1;
        callback->next = D_00288C48[callback->channel].next;
        D_00288C48[callback->channel].next = callback;
        callback->next->prev = callback;
        callback->prev = &D_00288C48[callback->channel];
        if (old)
            func_0019A540();
        if (was_empty) {
            while (!SendSoundCommand(callback->channel, 1, D_00288F88[callback->channel]))
                ;
        }
        return 1;
    }
    return 0;
}
