/* func_001828B8 -- 556 bytes.
 *
 * A function of the boot executable at 0x001828B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Four routines for a clock record. The first two convert year, month, day,
 * hour, minute and second in place, from packed decimal to binary and back.
 * The other two move a binary record one day forward or back; the month
 * lengths come from a table, with 29 days for February when the year is a
 * multiple of 4, and the month and the two-digit year wrap.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5D48.c,
 * src/boot/func_01EC5DB0.c, src/boot/func_01EC5E18.c and
 * src/boot/func_01EC5ED0.c.
 */

typedef struct {
    unsigned char status;
    unsigned char second;   /* 0x01 */
    unsigned char minute;   /* 0x02 */
    unsigned char hour;     /* 0x03 */
    unsigned char week_day;
    unsigned char day;      /* 0x05 */
    unsigned char month;    /* 0x06 */
    unsigned char year;     /* 0x07 */
} ClockRecord;

/* The lengths of the twelve months. */
typedef struct {
    char days[12];
} MonthTable;

extern const MonthTable D_00204508;
extern unsigned char func_00182868(unsigned char value);
extern unsigned char func_00182898(unsigned char value);

void func_001828B8(ClockRecord *clock)
{
    clock->year = func_00182898(clock->year);
    clock->month = func_00182898(clock->month);
    clock->day = func_00182898(clock->day);
    clock->hour = func_00182898(clock->hour);
    clock->minute = func_00182898(clock->minute);
    clock->second = func_00182898(clock->second);
}

void func_00182920(ClockRecord *clock)
{
    clock->year = func_00182868(clock->year);
    clock->month = func_00182868(clock->month);
    clock->day = func_00182868(clock->day);
    clock->hour = func_00182868(clock->hour);
    clock->minute = func_00182868(clock->minute);
    clock->second = func_00182868(clock->second);
}

void func_00182988(ClockRecord *clock)
{
    MonthTable months = D_00204508;

    clock->day++;
    if (clock->year % 4 == 0)
        months.days[1] = 29;
    if (months.days[clock->month - 1] < clock->day) {
        clock->day = 1;
        clock->month++;
        if (clock->month == 13) {
            if (clock->year == 99)
                clock->year = 0;
            else
                clock->year++;
            clock->month = 1;
        }
    }
}

void func_00182A40(ClockRecord *clock)
{
    MonthTable months = D_00204508;

    clock->day--;
    if (clock->year % 4 == 0)
        months.days[1] = 29;
    if (clock->day == 0) {
        clock->month--;
        if (clock->month == 0) {
            if (clock->year == 0)
                clock->year = 99;
            else
                clock->year--;
            clock->month = 12;
        }
        clock->day = months.days[clock->month - 1];
    }
}
