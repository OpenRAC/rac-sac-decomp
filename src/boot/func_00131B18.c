/* func_00131B18 -- 424 bytes.
 *
 * A function of the boot executable at 0x00131B18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * The 5th and 6th arguments are passed in $t0 and $t1 (boot ABI). The large
 * path is the fall-through path, which is what produces the retail branch
 * layout. Sibling of func_00131CC0: same shape, different calls.
 */

extern void func_0012E828(int a0, int a1, int a2);
extern void func_00132118(int a0, int a1, int a2, int a3);
extern void func_0012F850(int a0, int a1, int a2, int a3);
extern void func_00132200(int a0, int a1, int a2, int a3);
extern void func_0012E190(int a0, int a1, int a2);
extern void func_0012FA60(int a0, int a1, int a2, int a3);
extern void func_001308E8(int a0, int a1);
extern void func_00132008(int a0);
extern void func_00131468(int a0, int a1);
extern void func_001320D0(int a0);
extern void func_001322C8(int a0);
extern void func_00132350(int a0);

void func_00131B18(int n, int p, int q, int r, int t)
{
    int m;

    if (n >= 0x21) {
        m = n >> 2;
        func_0012E828(n, p, t + (r - m) * 4);

        if (n >= 0x201) {
            func_00132118(m, p, r, t);
            func_0012F850(m, p + m * 4, r, t);
            func_00132118(m, p + m * 8, r, t);
            func_00132118(m, p + m * 12, r, t);
        } else if (m >= 0x21) {
            func_0012FA60(n, p, r, t);
        } else {
            func_00132200(n, p, r, t);
        }

        func_0012E190(n, q, p);
    } else {
        if (n >= 9) {
            if (n == 0x20) {
                func_001308E8(p, t - 0x20 + r * 4);
                func_00132008(p);
            } else {
                func_00131468(p, t);
                func_001320D0(p);
            }
        } else {
            if (n == 8)
                func_001322C8(p);
            else if (n == 4)
                func_00132350(p);
        }
    }
}
