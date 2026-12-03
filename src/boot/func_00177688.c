/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00139AE0.c.
 * Preserve the upstream notices accompanying the C source. */

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac2-decomp func_00126F60 (commit 1243c8ea) */
extern void func_00177628(char *, int);
extern int D_001CD840[];
extern int D_00203880[];
extern int func_00177768(void *);
int func_00177688(int arg0) {
    char buf[0x14];
    int var3;
    int i;

    var3 = *(volatile unsigned int *)0x1000E000 & 1;

    for (i = 0; i < 10; i++) {
        if (D_00203880[i] != 0) {
            int *p = (int *)D_001CD840[i];
            p[0] = 0;
            p[0xC] = 0;
            p[4] = 0;
            p[0x14] = 0;
            p[0x10] = 0;
            p[0x20] = 0;
        }
    }

    *(unsigned int *)0x1000E010 = 0xFF1F;
    *(unsigned int *)0x1000E010 = *(volatile unsigned int *)0x1000E010 & 0xFF1F0000;

    func_00177628(buf, 0x14);
    func_00177768(buf);

    if (arg0 == 1) {
        *(volatile unsigned int *)0x1000E000 = *(volatile unsigned int *)0x1000E000 | 1;
    }
    return var3;
}
