/* func_0019BDF8 -- 268 bytes.
 *
 * Sets the function of a timer, its argument and the time at which it is called.
 * Without a function the timer loses its alarm. Returns 0, or an error for a bad
 * number and for a timer whose own function is running.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/0012E6D0.c (GPL-3.0).
 */

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *previous;
    unsigned int id;
    unsigned int flags;                 /* 1: runs, 2: has an alarm */
    unsigned long start;
    unsigned long elapsed;
    unsigned long alarm;
    void *callback;
    void *gp;
    void *argument;
} TimerCounter;

typedef struct TimerState {
    unsigned long overflows;
    int unk8;
    int unkC;
    int unk10;
    void *free;
    TimerCounter *first;
    volatile int active;                /* set by the interrupt handler */
    TimerCounter *next;
} TimerState;

extern TimerState D_001D1158;
extern void func_0019B150(unsigned long now);
extern void func_0019B2E0(TimerCounter *timer);
extern TimerCounter *func_0019B368(TimerCounter *timer);
extern unsigned long func_0019B658(void);

/* Stores the global pointer, which C cannot name; values read from memory before are read again. */
static __inline__ void EeStoreGpClobber(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p) : : "memory");
}

int func_0019BDF8(int id, unsigned long alarm, void *callback, void *argument)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);

    if (id < 0 || (id & 0x3FF) != timer->id) return 0x80008002;
    if (D_001D1158.active == id) return 0x80000010;
    if (timer->flags & 2) {
        TimerCounter *next = func_0019B368(timer);

        if (D_001D1158.next == timer) D_001D1158.next = next;
    }
    timer->callback = callback;
    if (callback == 0) {
        timer->flags &= ~2;
    } else {
        timer->alarm = alarm;
        timer->flags |= 2;
        EeStoreGpClobber(&timer->gp);
        timer->argument = argument;
        if (timer->flags & 1) func_0019B2E0(timer);
    }
    func_0019B150(func_0019B658());
    return 0;
}
