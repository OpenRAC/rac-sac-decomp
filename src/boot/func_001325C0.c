/* func_001325C0 -- 204 bytes.
 *
 * A function of the boot executable at 0x001325C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms the four quarters of a block of the second kind, which holds 128
 * or 64 values. The second and fourth quarter get the transform with the extra
 * rotation, the first and third the plain one, each with its part of the
 * weight table.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA318.c.
 */

extern void func_001308E8(float *, const float *);
extern void func_00130DC8(float *, const float *);
extern void func_00131468(float *, const float *);
extern void func_00131620(float *, const float *);

void func_001325C0(int length, float *samples, int table_length, const float *table)
{
    if (length == 128) {
        const float *main_table = table + (table_length - 8);
        const float *alternate_table;
        func_001308E8(samples, main_table);
        alternate_table = table + (table_length - 32);
        func_00130DC8(samples + 32, alternate_table);
        func_001308E8(samples + 64, main_table);
        func_00130DC8(samples + 96, alternate_table);
    } else {
        const float *small_table = table + (table_length - 16);
        func_00131468(samples, small_table);
        func_00131620(samples + 16, small_table);
        func_00131468(samples + 32, small_table);
        func_00131620(samples + 48, small_table);
    }
}
