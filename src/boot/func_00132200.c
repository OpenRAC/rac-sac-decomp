/* func_00132200 -- 200 bytes.
 *
 * A function of the boot executable at 0x00132200; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms the four quarters of a block of the first kind, which holds 128
 * or 64 values. The second quarter gets the transform with the extra rotation,
 * the other three the plain one, each with its part of the weight table.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB9F58.c.
 */

extern void func_001308E8(float *, const float *);
extern void func_00130DC8(float *, const float *);
extern void func_00131468(float *, const float *);
extern void func_00131620(float *, const float *);

void func_00132200(int length, float *samples, int table_length, const float *table)
{
    if (length == 128) {
        const float *main_table = table + (table_length - 8);
        func_001308E8(samples, main_table);
        func_00130DC8(samples + 32, table + (table_length - 32));
        func_001308E8(samples + 64, main_table);
        func_001308E8(samples + 96, main_table);
    } else {
        const float *small_table = table + (table_length - 16);
        func_00131468(samples, small_table);
        func_00131620(samples + 16, small_table);
        func_00131468(samples + 32, small_table);
        func_00131468(samples + 48, small_table);
    }
}
