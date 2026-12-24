/* func_00191B38 -- 236 bytes.
 *
 * A function of the boot executable at 0x00191B38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the helper thread that runs func_00191A60: creates its semaphore and
 * the thread, clears its two-word state, starts it with that state as argument
 * and sets the priority of the calling thread to 1. Returns the thread number,
 * or -1 when the thread already exists or cannot be created.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/InitThread.c.
 */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    int f0;
    void *f4;
    void *f8;
    int fC;
    void *f10;
    int f14;
    int f18;
    u32 f1C;
    u32 f20;
    u8 pad24[0x30 - 0x24];
} Type1;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    u32 f10;
    u32 f14;
} Type2;
extern int D_001D0110;
extern int D_0028F450;
extern int D_0028F458[];
extern u8 D_0028F050[];
extern u8 D_0020E0F0[];
extern char D_00205558[];
extern int func_00190D60();
extern int func_00190D70();
extern int func_00190B60();
extern int func_00191EA0();
extern int func_00190C50();
extern int func_00190BF0();
extern void func_00191A60();

int func_00191B38(void)
{
    Type1 tp;
    Type2 sp;

    if (D_001D0110 > 0) {
        return -1;
    }
    sp.f4 = 0xFF;
    sp.f8 = 0;
    sp.f14 = (u32)D_00205558;
    D_0028F450 = func_00190D60(&sp);
    if (D_0028F450 < 0) {
        return -1;
    }
    tp.f4 = func_00191A60;
    tp.f8 = D_0028F050;
    tp.fC = 0x400;
    tp.f10 = D_0020E0F0;
    tp.f14 = 0;
    tp.f20 = (u32)D_00205558;
    D_001D0110 = func_00190B60(&tp);
    if (D_001D0110 < 0) {
        func_00190D70(D_0028F450);
        return -1;
    }
    D_0028F458[0] = 0;
    D_0028F458[1] = 0;
    func_00191EA0(D_001D0110, D_0028F458);
    func_00190BF0(func_00190C50(), 1);
    return D_001D0110;
}
