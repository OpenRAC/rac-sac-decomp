/* func_00182AE8 -- 48 bytes.
 *
 * A function of the boot executable at 0x00182AE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a binary clock record one hour forward and to the next day after hour
 * 23.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5F78.c.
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

extern void func_00182988(ClockRecord *clock);

void func_00182AE8(ClockRecord *clock)
{
    clock->hour++;
    if (clock->hour == 24) {
        clock->hour = 0;
        func_00182988(clock);
    }
}
