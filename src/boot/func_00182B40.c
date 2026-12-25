/* func_00182B40 -- 140 bytes.
 *
 * A function of the boot executable at 0x00182B40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds a signed number of minutes to a clock record in packed decimal. It
 * converts the record to binary, moves the hour on or back once for every 60
 * minutes that leave the range, stores the minute and converts the record
 * back.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5FD0.c.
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

extern void func_001828B8(ClockRecord *clock);
extern void func_00182920(ClockRecord *clock);
extern void func_00182AE8(ClockRecord *clock);
extern void func_00182B18(ClockRecord *clock);

void func_00182B40(ClockRecord *clock, int minutes)
{
    int total;

    func_001828B8(clock);
    total = clock->minute + minutes;
    if (total >= 0) {
        while (total >= 60) {
            total -= 60;
            func_00182AE8(clock);
        }
        clock->minute = total;
    } else {
        while (total < 0) {
            total += 60;
            func_00182B18(clock);
        }
        clock->minute = total;
    }
    func_00182920(clock);
}
