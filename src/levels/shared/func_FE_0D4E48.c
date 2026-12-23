/* func_FE_0D4E48 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts every field of a clock record in place, from the year down to the
 * second, with the byte conversion helper.
 */

typedef struct ClockRecord {
    unsigned char stat;     /* 0x00 */
    unsigned char second;   /* 0x01 */
    unsigned char minute;   /* 0x02 */
    unsigned char hour;     /* 0x03 */
    unsigned char pad_04;   /* 0x04 */
    unsigned char day;      /* 0x05 */
    unsigned char month;    /* 0x06 */
    unsigned char year;     /* 0x07 */
} ClockRecord;

extern int func_FE_0D4D90(unsigned char value);

void func_FE_0D4E48(ClockRecord *clock)
{
    clock->year = func_FE_0D4D90(clock->year);
    clock->month = func_FE_0D4D90(clock->month);
    clock->day = func_FE_0D4D90(clock->day);
    clock->hour = func_FE_0D4D90(clock->hour);
    clock->minute = func_FE_0D4D90(clock->minute);
    clock->second = func_FE_0D4D90(clock->second);
}
