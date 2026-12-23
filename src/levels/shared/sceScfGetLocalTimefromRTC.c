/* sceScfGetLocalTimefromRTC -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a clock reading from Japanese time to local time, with the time zone
 * and the summer time setting.
 */

extern void func_FE_0D5068(void *, int);
extern int sceScfGetTimeZone(void);
extern int sceScfGetSummerTime(void);

void sceScfGetLocalTimefromRTC(void *rtc)
{
    func_FE_0D5068(rtc, sceScfGetTimeZone() - 540 + sceScfGetSummerTime() * 60);
}
