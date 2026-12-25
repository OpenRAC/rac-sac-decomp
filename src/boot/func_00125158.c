/* func_00125158 -- 428 bytes.
 *
 * A function of the boot executable at 0x00125158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills the sound buffer of one channel from the callbacks that are playing
 * and starts its transfer to the given I/O memory. When no callback wrote
 * anything the buffer is cleared, but only once until sound follows again.
 * The state and the links of a callback are volatile because interrupt code
 * and the main program share them.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAE698.c.
 */

struct SoundCallback {
    int copy;
    short *output;
    unsigned int size;
    volatile int state;
    unsigned int channel;
    int (*callback)(struct SoundCallback *);
    struct SoundCallback *volatile previous;
    struct SoundCallback *volatile next;
};

typedef struct {
    void *source;
    unsigned int target;
    unsigned int size;
    unsigned int mode;
} SifDmaData;

extern int D_001B7904;
extern int D_001B7958[2];
extern short *D_001B7960[2];
extern struct SoundCallback D_00288C48[2];
extern struct SoundCallback D_00288C88[2];
extern void func_00191658(void *begin, void *end);
extern int func_00193AD8(int transfer, int count);
extern void func_001278F8(void *target, int value, unsigned int bytes);

void func_00125158(unsigned int channel, unsigned int target)
{
    SifDmaData transfer;
    struct SoundCallback *callback;
    struct SoundCallback *next;
    int silent = 1;

    next = D_00288C48[channel].next;
    while (next != &D_00288C88[channel]) {
        callback = next;
        next = next->next;
        if (callback->state == 2) {
            callback->output = D_001B7960[channel];
            callback->copy = silent;
            callback->size = 2048;
            if (callback->callback && !D_001B7904) {
                if (callback->callback(callback))
                    silent = 0;
            }
        }
    }
    if (silent) {
        if (D_001B7958[channel] == 0) {
            D_001B7958[channel] = 1;
            func_001278F8(D_001B7960[channel], 0, 2048);
            func_00191658(D_001B7960[channel], (char *)D_001B7960[channel] + 2047);
        }
    } else {
        D_001B7958[channel] = 0;
        func_00191658(D_001B7960[channel], (char *)D_001B7960[channel] + 2047);
    }
    transfer.source = D_001B7960[channel];
    transfer.target = target;
    transfer.size = 2048;
    transfer.mode = 0;
    func_00193AD8((int)&transfer, 1);
}
