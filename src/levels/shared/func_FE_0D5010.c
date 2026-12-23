/* func_FE_0D5010 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the clock by one hour, and calls the day helper past midnight.
 */

typedef struct {
    unsigned char stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

extern void func_FE_0D4EB0(sceCdCLOCK *);

void func_FE_0D5010(sceCdCLOCK *rtc)
{
    rtc->hour++;
    if (rtc->hour == 24) {
        rtc->hour = 0;
        func_FE_0D4EB0(rtc);
    }
}
