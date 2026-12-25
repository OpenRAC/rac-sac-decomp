/* func_00126808 -- 408 bytes.
 *
 * A function of the boot executable at 0x00126808; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Removes a registered sound callback from the list of its channel with
 * interrupts disabled and clears its state. When the list becomes empty it
 * repeats command 4 with the enable flag cleared until the send succeeds.
 * Before each try it waits until the interrupt handler has set the ready word.
 * Returns 0 when the link is not running or the callback is not registered,
 * otherwise 1. The state, the links, the ready word and the handler flag are
 * volatile because the reply handler changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPUnregisterSoundCallback.c.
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

int func_00126808(struct RadSoundCallback *callback)
{
    int old;
    int empty;
    unsigned int channel;

    if (D_001B7900 && callback && (callback->state == 1 || callback->state == 2)) {
        old = func_0019A4F0();
        callback->state = 0;
        channel = callback->channel;
        callback->prev->next = callback->next;
        callback->next->prev = callback->prev;
        empty = D_00288C48[channel].next == &D_00288C88[channel];
        if (old)
            func_0019A540();
        if (empty) {
            while (!SendSoundCommand(callback->channel, 0, 0))
                ;
        }
        return 1;
    }
    return 0;
}
