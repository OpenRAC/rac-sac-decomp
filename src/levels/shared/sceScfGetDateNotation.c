/* sceScfGetDateNotation -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the date-notation setting: a fixed value on one hardware variant,
 * otherwise a two-bit field taken from the OSD configuration word.
 *
 * Adapted from rac5-sm-decomp src/boot/sceScfGetSummerTime.c.
 */
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern u8 D_FE_0010C60B;
extern void GetOsdConfigParam();
extern s32 GetOsdConfigParam2();
extern s32 func_FE_0D4AC8();

struct M2c_SummerWork { u32 config; u8 summer; };

u8 sceScfGetDateNotation(void)
{
    struct M2c_SummerWork work;
    u8 result;

    if (func_FE_0D4AC8() != 0) {
        result = D_FE_0010C60B;
    } else {
        GetOsdConfigParam(&work.config);
        if (((work.config >> 13) & 7) == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&work.summer, 1, 1);
            result = work.summer >> 6;
        }
    }
    return result;
}
