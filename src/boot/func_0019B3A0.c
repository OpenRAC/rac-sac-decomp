/* func_0019B3A0 -- 692 bytes.
 *
 * Interrupt handler of hardware timer 2. Counts the overflows, runs the
 * function of every waiting timer that has ended, each with the global
 * pointer it was registered with, and puts the timer back into the list when
 * the function gives a new period, at least 0x3999 ticks. A function that
 * returns -1 frees its timer; one that returns 0 only ends the alarm, and the
 * timer runs on. Then sets the compare register for the next timer. The retail
 * code also reads the time once more at the end and does not use it.
 *
 * The timer types are adapted from OpenRAC/rac5-sm-decomp,
 * src/boot/func_01ED9668.c, iSetTimerHandler.c and InitTimer.c (GPL-3.0).
 */

typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    int id;                         /* 0x08 */
    unsigned int flags;             /* 0x0C */
    TimerTick start;                /* 0x10 */
    TimerTick elapsed;              /* 0x18 */
    TimerTick alarm_ticks;          /* 0x20 */
    TimerTick (*handler)(int id, TimerTick alarm, TimerTick now, void *argument, void *pc);
    void *gp;                       /* 0x2C */
    void *argument;                 /* 0x30 */
} TimerCounter;

typedef struct {
    volatile TimerTick overflows;   /* 0x00 */
    char pad_08[8];
    volatile int used;              /* 0x10, changed by timer interrupts */
    TimerCounter *free;             /* 0x14 */
    TimerCounter *head;             /* 0x18 */
    int current;                    /* 0x1C */
    TimerCounter *next;             /* 0x20 */
} TimerState;

#define T2_COUNT (*(volatile unsigned int *)0x10001000)
#define T2_MODE (*(volatile unsigned int *)0x10001010)

/* Waits until every access to memory is done. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Switches the interrupts on. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

/* Loads the global pointer from memory. */
static __inline__ void EeLoadGp(void **from)
{
    __asm__ __volatile__("lw $28,%0" : : "m"(*from) : "memory");
}

extern TimerState D_001D1158;
extern void func_0019ADE0(unsigned int mode);
extern void func_0019B150(TimerTick now);
extern void func_0019B2E0(TimerCounter *timer);
extern TimerCounter *func_0019B368(TimerCounter *timer);

/* The time now, in ticks of the bus clock. */
static __inline__ TimerTick ReadTime(void)
{
    unsigned int count = T2_COUNT;
    unsigned int mode = T2_MODE;

    if (mode & 0x800) {
        D_001D1158.overflows++;
        func_0019ADE0(mode & ~0x400);
        count = T2_COUNT;
    }
    return (D_001D1158.overflows << 16 | count) << ((mode & 3) * 4);
}

int func_0019B3A0(int cause, void *argument, void *pc)
{
    TimerCounter *timer;

    if (T2_MODE & 0x400) {
        for (timer = D_001D1158.head; timer != 0; timer = D_001D1158.next) {
            TimerTick expiry;
            TimerTick now;
            TimerTick period;

            expiry = timer->alarm_ticks + timer->start - timer->elapsed;
            now = ReadTime();
            if (now < expiry)
                break;
            D_001D1158.next = func_0019B368(timer);
            D_001D1158.current = (int)timer << 4 | timer->id;
            now = now + timer->elapsed - timer->start;
            EeLoadGp(&timer->gp);
            period = timer->handler((int)timer << 4 | timer->id, timer->alarm_ticks,
                                    now, timer->argument, pc);
            if (period == 0) {
                timer->flags &= ~2U;
            } else if (period == (TimerTick)-1) {
                timer->id = 0;
                timer->flags = 0;
                timer->next = D_001D1158.free;
                D_001D1158.free = timer;
                D_001D1158.used--;
            } else {
                if (period < 0x3999)
                    period = 0x3999;
                timer->alarm_ticks += period;
                func_0019B2E0(timer);
            }
        }
    }
    D_001D1158.current = -1;
    D_001D1158.next = 0;
    func_0019B150(ReadTime());
    ReadTime();
    EeSync();
    EeEnableInterrupts();
    return 0;
}
