/* func_FE_0D5068 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an offset in minutes to the clock, carrying into the hours in either
 * direction.
 */

typedef struct {
    unsigned char stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

extern void func_FE_0D4DE0(sceCdCLOCK *);
extern void func_FE_0D4E48(sceCdCLOCK *);
extern void func_FE_0D5010(sceCdCLOCK *);
extern void func_FE_0D5040(sceCdCLOCK *);

void func_FE_0D5068(sceCdCLOCK *rtc, int offset)
{
    int minute;

    func_FE_0D4DE0(rtc);
    minute = rtc->minute + offset;
    if (minute >= 0) {
        while (minute >= 60) {
            minute -= 60;
            func_FE_0D5010(rtc);
        }
    } else {
        while (minute < 0) {
            minute += 60;
            func_FE_0D5040(rtc);
        }
    }
    rtc->minute = minute;
    func_FE_0D4E48(rtc);
}
