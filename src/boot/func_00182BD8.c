/* func_00182BD8 -- 72 bytes.
 *
 * A function of the boot executable at 0x00182BD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts the real-time-clock record at the pointer in place to local time.
 * The offset in minutes is the configured time zone plus 60 when summer time
 * is active, minus 540.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceScfGetLocalTimefromRTC.c.
 */

extern int func_001826E0(void);
extern unsigned char sceScfGetSummerTime(void);
extern void func_00182B40(void *rtc, int minutes);

void func_00182BD8(void *rtc)
{
    int timezone = func_001826E0();
    int summer = sceScfGetSummerTime() * 60 - 540;

    func_00182B40(rtc, timezone + summer);
}
