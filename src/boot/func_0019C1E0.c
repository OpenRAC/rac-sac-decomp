/* func_0019C1E0 -- 300 bytes.
 *
 * A function of the boot executable at 0x0019C1E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts an alarm that calls a function after a time. Takes a free alarm
 * record and a timer, stores the function and its argument and starts the
 * timer. Returns the alarm number, 0x80000016 without a function, 0x80008005
 * without a free record or the error of the timer. The record is tested once
 * when it is taken from the free list and again before use; the retail code
 * performs both tests.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/SetTimerAlarm.c.
 */

typedef struct AlarmRecord {
    struct AlarmRecord *next;
    volatile int id;                /* cleared by the timer interrupt */
    void *callback;
    void *arg;
} AlarmRecord;

extern AlarmRecord *D_002958C0;
extern int func_0019B798(void);
extern int func_0019BF08(int id, int time, void *cb, void *arg);
extern void func_0019BA50(int id);
extern unsigned long func_0019C180(int timer, unsigned long time, unsigned long now, AlarmRecord *alarm);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Takes the first record from the free list. */
static __inline__ AlarmRecord *TakeFreeAlarm(void)
{
    AlarmRecord *alarm = D_002958C0;

    if (alarm) {
        D_002958C0 = alarm->next;
    }
    return alarm;
}

int func_0019C1E0(int time, void *callback, void *arg)
{
    AlarmRecord *p;
    int di;
    int id;

    if (callback == 0) {
        return 0x80000016;
    }
    di = func_0019A4F0();
    p = TakeFreeAlarm();
    if (p == 0) {
        if (di) {
            func_0019A540();
        }
        return 0x80008005;
    }
    id = func_0019B798();
    if (id < 0) {
        p->next = D_002958C0;
        D_002958C0 = p;
        p->id = 0;
        if (di) {
            func_0019A540();
        }
        return id;
    }
    p->callback = callback;
    p->arg = arg;
    p->id = id;
    func_0019BF08(id, time, func_0019C180, p);
    func_0019BA50(id);
    if (di) {
        func_0019A540();
    }
    return ((unsigned int)p << 4) | (id & 0xFE) | 1;
}
