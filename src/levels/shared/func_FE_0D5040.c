/* func_FE_0D5040 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the clock back by one hour, and calls the day helper before midnight.
 */

typedef struct {
    unsigned char stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

extern void func_FE_0D4F68(sceCdCLOCK *);

void func_FE_0D5040(sceCdCLOCK *rtc)
{
    if (rtc->hour == 0) {
        rtc->hour = 23;
        func_FE_0D4F68(rtc);
    } else {
        rtc->hour--;
    }
}
