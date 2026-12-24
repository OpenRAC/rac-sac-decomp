/* func_00193B10 -- 640 bytes.
 *
 * A function of the boot executable at 0x00193B10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the command link to the I/O processor once. With interrupts off it
 * fills the record of the two command buffers and the system registers, clears
 * the 32 handler entries and the 32 registers, and installs the handlers of
 * commands 0 and 1. It then installs and enables the DMA interrupt handler and
 * announces the receive buffer to the I/O processor, after waiting for it when
 * it has not started yet. A later call only turns interrupts on again.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifInitCmd.c.
 */

typedef struct {
    void *f0;
    void *f4;
    int f8;
    void *fC;
    int f10;
    int f14;
    int f18;
    int *f1C;
} Type1;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    int pad;
} Type2;
typedef struct {
    unsigned char pad0[0xC];
    int fC;
    void *f10;
} Type3;
extern int D_001D0118;
extern int D_0028FF40[];
extern int D_0028FD94[];
extern unsigned char D_0028FCC0[];
extern unsigned char D_0028FD40[];
extern Type1 D_0028FD98;
extern Type2 D_0028FDC0[];
extern Type3 D_0028FD80;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00190FE0(int);
extern void func_00191140(void);
extern int func_00190A70(int, void *, int);
extern int func_00191978(int);
extern unsigned int func_00191170();
extern int func_00191160(int, int);
extern int func_00193FF8(int, int, int, int, int, int);
extern void func_00193930();
extern void func_00193910();
extern void func_00194078();

void func_00193B10(void)
{
    int i;
    int r;

    func_0019A4F0();
    if (D_001D0118 != 0) {
        func_0019A540();
        return;
    }
    D_001D0118 = 1;
    D_0028FD98.f0 = (void *)((unsigned int)D_0028FCC0 | 0x20000000);
    D_0028FD98.f4 = (void *)((unsigned int)D_0028FD40 | 0x20000000);
    D_0028FD98.f8 = 0;
    D_0028FD98.fC = D_0028FDC0;
    D_0028FD98.f10 = 0x20;
    D_0028FD98.f14 = 0;
    D_0028FD98.f18 = 0;
    D_0028FD98.f1C = D_0028FF40;
    for (i = 0; i < 0x20; i++) {
        D_0028FDC0[i].fn = 0;
        D_0028FDC0[i].arg = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_0028FF40[i] = 0;
    }
    D_0028FDC0[0].fn = func_00193930;
    D_0028FDC0[1].fn = func_00193910;
    D_0028FDC0[0].arg = &D_0028FD98;
    D_0028FDC0[1].arg = &D_0028FD98;
    func_0019A540();
    func_00190FE0(0);
    if (*(volatile unsigned int *)0x1000E010 & 0x20) {
        *(volatile unsigned int *)0x1000E010 = 0x20;
    }
    if (!(*(volatile unsigned int *)0x1000C000 & 0x100)) {
        func_00191140();
    }
    D_0028FD94[0] = func_00190A70(5, func_00194078, 0);
    func_00191978(5);
    r = func_00191170(0x80000000);
    D_0028FD98.f8 = r;
    if (r != 0) {
        D_0028FD80.f10 = D_0028FCC0;
        func_00193FF8(0x80000000, (int)&D_0028FD80, 0x14, 0, 0, 0);
        return;
    }
    while (!(func_00191170(4) & 0x20000)) {
    }
    r = func_00191170(2);
    D_0028FD98.f8 = r;
    func_00191160(0x80000000, r);
    func_00191160(0x80000001, (int)&D_0028FD98);
    D_0028FD80.f10 = D_0028FCC0;
    D_0028FD80.fC = 0;
    func_00193FF8(0x80000002, (int)&D_0028FD80, 0x14, 0, 0, 0);
}
