/* func_0019C130 -- 172 bytes.
 *
 * A function of the boot executable at 0x0019C130; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Links the 64 alarm records into the free list and returns 0. The loop also
 * links the last record to the address after the array, and the retail code
 * then overwrites that link with 0. The unit also
 * holds func_0019C180, the timer function of every alarm: it calls the
 * function of the alarm with the alarm number and the times. When that returns
 * 0 the record goes back to the free list and the timer ends with -1; any other
 * result is the time to the next call and is returned.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_InitAlarm.c and
 * src/boot/func_01ED9F10.c.
 */

/* The timer interrupt runs func_0019C180 while threads set and release alarms,
 * so the timer number is volatile. */
typedef struct AlarmRecord {
    struct AlarmRecord *next;       /* 0x00 */
    volatile int timer;             /* 0x04 */
    unsigned long (*function)(int alarm, unsigned long time, unsigned long now, void *argument);
    void *argument;                 /* 0x0C */
} AlarmRecord;

extern AlarmRecord D_002954C0[];
extern AlarmRecord *D_002958C0;     /* free records */

int func_0019C130(void) {
    int i;

    D_002958C0 = D_002954C0;
    for (i = 63; i >= 0; i--) D_002954C0[i].next = &D_002954C0[i + 1];
    D_002954C0[63].next = 0;
    return 0;
}

unsigned long func_0019C180(int timer, unsigned long time, unsigned long now, AlarmRecord *alarm)
{
    unsigned long next = alarm->function(((int)alarm << 4) | (timer & 0xFE) | 1, time, now, alarm->argument);

    if (next == 0) {
        alarm->next = D_002958C0;
        D_002958C0 = alarm;
        alarm->timer = 0;
        return -1;
    }
    return next;
}
