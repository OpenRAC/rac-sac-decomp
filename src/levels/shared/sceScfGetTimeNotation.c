/* sceScfGetTimeNotation -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the console's time notation setting: the stored value on a
 * T10K, otherwise the bit from the extended OSD configuration.
 *
 * Adapted from rac5-sm-decomp src/boot/sceScfGetSummerTime.c.
 */
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern u8 D_FE_0010C60F[];
extern void GetOsdConfigParam();
extern s32 GetOsdConfigParam2();
extern s32 func_FE_0D4AC8();
struct M2c_SummerWork { u32 config; u8 summer; };
u8 sceScfGetTimeNotation(void) {
    struct M2c_SummerWork work;
    u8 result;

    if (func_FE_0D4AC8() != 0) {
        result = D_FE_0010C60F[0];
    } else {
        GetOsdConfigParam(&work.config);
        if (((work.config >> 13) & 7) == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&work.summer, 1, 1);
            result = (work.summer >> 5) & 1;
        }
    }
    return result;
}
