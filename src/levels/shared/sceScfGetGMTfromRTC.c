/* sceScfGetGMTfromRTC -- 8 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a clock reading from Japanese time to GMT, 540 minutes earlier.
 */

extern void func_FE_0D5068(void *, int);

void sceScfGetGMTfromRTC(void *rtc)
{
    func_FE_0D5068(rtc, -540);
}
