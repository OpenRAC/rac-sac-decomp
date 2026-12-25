/* func_0019C4A8 -- 120 bytes.
 *
 * A function of the boot executable at 0x0019C4A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an alarm like func_0019C400, but leaves the interrupt state alone:
 * frees its timer and puts the record back on the free list. Returns 0, the
 * error of the timer or 0x80008002 when the number does not belong to a
 * running alarm.
 */

typedef struct AlarmRecord {
    struct AlarmRecord *next;
    volatile int timer;             /* cleared by the timer interrupt */
    void *function;
    void *argument;
} AlarmRecord;

extern AlarmRecord *D_002958C0;     /* free records */
extern int func_0019B7E0(int id);

int func_0019C4A8(int id)
{
    AlarmRecord *alarm = (AlarmRecord *)(((unsigned int)id >> 8) << 4);
    int result;

    if (id < 0 || ((id ^ alarm->timer) & 0xFF) != 0) {
        return 0x80008002;
    }
    result = func_0019B7E0(alarm->timer);
    if (result == 0) {
        alarm->next = D_002958C0;
        D_002958C0 = alarm;
        alarm->timer = 0;
    }
    return result;
}
