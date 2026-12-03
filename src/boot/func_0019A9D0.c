/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012D8B8.c.
 * Preserve the upstream notices accompanying the C source. */

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124DB8 (NTSC-U func_00124DB8, commit 403f30a9) */
extern char *D_001D1500;
extern int D_001D09A8[];
extern void func_0019A9C0(int a, int b);
extern void *func_0019A980(void *dst, void *src, int n);
extern int func_00184E98();

char *func_0019A9D0(char *arg0, int arg1, char **arg2)
{
    char *p;
    char *buf;
    char *ret;
    int len;
    int i;

    p = D_001D1500;
    buf = p + 0x40;
    ret = buf;
    func_0019A9C0(D_001D09A8[0], D_001D09A8[1]);
    if (arg1 >= 16) {
        arg1 = 15;
    }
    func_0019A980(p, &buf, 4);
    p += 4;
    len = func_00184E98(arg0) + 1;
    func_0019A980(buf, arg0, len);
    buf += len;
    for (i = 0; i < arg1; i++) {
        func_0019A980(p, &buf, 4);
        p += 4;
        len = func_00184E98(arg2[i]) + 1;
        func_0019A980(buf, arg2[i], len);
        buf += len;
    }
    return ret;
}
