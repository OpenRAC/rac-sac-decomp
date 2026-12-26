/* func_00126340 -- 364 bytes.
 *
 * Tells the sound processor how much of the sound buffer is used. Keeps the
 * value and the time in the record of the sound, and sends a packet with the
 * command 3 when the value is lower than any before; it waits first until the
 * last packet is on its way. Returns the lowest value so far, or 0 for a
 * record that is not open.
 */

#define TICKS_PER_MILLISECOND 0x48000

typedef struct {
    volatile int state;             /* 0x00 */
    int unk_04;
    unsigned int used;              /* 0x08 */
    unsigned int time;              /* 0x0C */
} SoundRecord;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int command;                    /* 0x0C */
    unsigned int value;             /* 0x10 */
} Packet;

typedef unsigned int (*SendFunc)(int channel, void *packet, int size, int a3, int a4, int a5);

/* Reads the cycle counter of the processor. */
static __inline__ unsigned int EeCount(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$9" : "=r"(r));
    return r;
}

extern volatile unsigned int D_00288940;    /* counter at the last call */
extern volatile unsigned int D_00288944;    /* milliseconds of the overflows */
extern Packet D_00288980;
extern int D_00288BA0;                      /* channel */
extern volatile int D_00288BAC;             /* set when the packet is free */
extern int D_001B7908;                      /* inside an interrupt */
extern unsigned int D_001B790C;             /* lowest value */

extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern unsigned int func_00193FF8(int channel, void *packet, int size, int a3, int a4, int a5);
extern unsigned int func_00194038(int channel, void *packet, int size, int a3, int a4, int a5);

/* The time in milliseconds since the start. */
static __inline__ unsigned int ReadMilliseconds(void)
{
    int enabled = func_0019A4F0();
    unsigned int count = EeCount();

    if (count < D_00288940)
        D_00288944 += 14564;
    D_00288940 = count;
    count = count / TICKS_PER_MILLISECOND + D_00288944;
    if (enabled)
        func_0019A540();
    return count;
}

unsigned int func_00126340(SoundRecord *record, unsigned int used)
{
    if (record && (record->state == 1 || record->state == 2)) {
        if (used) {
            record->time = ReadMilliseconds();
            record->used = used;
            if (used < D_001B790C) {
                SendFunc send;

                D_001B790C = used;
                if (!D_00288BAC) {
                    do {
                    } while (!D_00288BAC);
                }
                D_00288980.command = 3;
                D_00288980.value = used;
                if (D_001B7908)
                    send = func_00194038;
                else
                    send = func_00193FF8;
                send(D_00288BA0, &D_00288980, sizeof(Packet), 0, 0, 0);
            }
            record->state = 2;
        }
        return D_001B790C;
    }
    return 0;
}
