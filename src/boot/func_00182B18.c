/* func_00182B18 -- 36 bytes.
 *
 * A function of the boot executable at 0x00182B18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a binary clock record one hour back and to hour 23 of the previous day
 * from hour 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5FA8.c.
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

extern void func_00182A40(ClockRecord *clock);

void func_00182B18(ClockRecord *clock)
{
    if (clock->hour == 0) {
        clock->hour = 23;
        func_00182A40(clock);
    } else {
        clock->hour--;
    }
}
