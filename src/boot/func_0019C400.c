/* func_0019C400 -- 168 bytes.
 *
 * A function of the boot executable at 0x0019C400; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an alarm with interrupts disabled: frees its timer and puts the
 * record back on the free list. Returns 0, or 0x80008002 when the number does
 * not belong to a running alarm. The result of freeing the timer is not used.
 */

typedef struct AlarmRecord {
    struct AlarmRecord *next;
    volatile int timer;             /* cleared by the timer interrupt */
    void *function;
    void *argument;
} AlarmRecord;

extern AlarmRecord *D_002958C0;     /* free records */
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_0019B8A0(int id);

int func_0019C400(int id)
{
    AlarmRecord *alarm = (AlarmRecord *)(((unsigned int)id >> 8) << 4);
    int enabled = func_0019A4F0();

    if (id < 0 || ((id ^ alarm->timer) & 0xFF) != 0) {
        if (enabled) {
            func_0019A540();
        }
        return 0x80008002;
    }
    func_0019B8A0(alarm->timer);
    alarm->next = D_002958C0;
    D_002958C0 = alarm;
    alarm->timer = 0;
    if (enabled) {
        func_0019A540();
    }
    return 0;
}
