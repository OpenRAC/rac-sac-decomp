/* func_0019AE00 -- 340 bytes.
 *
 * A function of the boot executable at 0x0019AE00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the 128 timer counters on a free list, sets up the alarm records
 * and installs the interrupt handler of hardware timer 2. Then programs the
 * timer with the given clock selection, resets its count unless it already
 * counts, and enables its interrupt. Returns 0, or a negative code when the
 * timer is already initialised or the handler cannot be installed. The loop
 * links the last counter to the address behind the array and the next
 * statement overwrites that link with 0; the retail code performs both stores.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/InitTimer.c.
 */

typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;
    unsigned int flags;
    TimerTick start;
    TimerTick elapsed;
    TimerTick alarm_ticks;
    int handler_words[6];
} TimerCounter;

typedef struct {
    TimerTick overflows;
    int interrupt_id;
    int serial;
    int used;
    TimerCounter *free_list;
    TimerCounter *head;
    int active;
} TimerState;

extern TimerState D_001D1158;
extern TimerCounter D_002934C0[128];
extern void *func_001848AC(void *buffer, int value, unsigned int size);
extern int func_0019C130(void);
extern int func_0019B3A0(int cause, void *argument, void *address);
extern int func_00190A50(int cause, int (*handler)(int, void *, void *), int next, void *argument);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_0019ADD0(unsigned int value);
extern void func_0019ADF0(unsigned int value);
extern void func_0019ADE0(unsigned int value);
extern int func_001918A8(int cause);

int func_0019AE00(int clock)
{
    int i;
    int id;
    int enabled;
    unsigned int mode;

    if (D_001D1158.interrupt_id >= 0)
        return 0x80008001;

    D_001D1158.overflows = 0;
    D_001D1158.used = 0;
    func_001848AC(D_002934C0, 0, sizeof(D_002934C0));
    D_001D1158.free_list = D_002934C0;
    for (i = 127; i >= 0; i--)
        D_002934C0[i].next = &D_002934C0[i + 1];
    D_002934C0[127].next = 0;
    func_0019C130();

    id = func_00190A50(11, func_0019B3A0, 0, 0);
    if (id < 0)
        return 0x80009021;
    D_001D1158.interrupt_id = id;

    enabled = func_0019A4F0();
    mode = *(volatile unsigned int *)0x10001010;
    mode = (mode & ~3u) | clock;
    mode |= 0x300;
    if (!(mode & 0x80)) {
        mode |= 0xC80;
        func_0019ADD0(0);
        func_0019ADF0(0xFFFF);
    }
    func_0019ADE0(mode);
    func_001918A8(11);
    if (enabled)
        func_0019A540();
    return 0;
}
