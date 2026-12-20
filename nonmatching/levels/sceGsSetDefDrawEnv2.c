/* sceGsSetDefDrawEnv2 -- 480 bytes. FE.REL 0x0C7D08 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x0; 17 of 120 words differ.
 * It links exactly at all 31 placements with the sdk991111sync compiler of
 * OpenRAC/rac5-sm-decomp (tools/compiler/build_gnu_ee.sh sdk991111sync) and
 * the gnu-ee-20261015 assembler. That is the composition of the
 * rac5-sdk991111sync profile, whose recorded scope (boot bodies ported from
 * rac5-sm-decomp) does not cover this body.
 * The attempt was built with a different compiler profile than the sibling,
 * so the stack frame is smaller (0x40 versus 0x70 bytes) and the saved
 * registers are stored in a different order, which changes the prologue,
 * epilogue and save slots. Near the end, the attempt places a call to an
 * undefined builtin just before its final store, where the retail stores
 * first and then executes a sync instruction. Mismatch class: stack frame
 * plus missing instruction.
 *
 * Fills a GS drawing environment for the second context's registers (frame,
 * z-buffer, offset, scissor, test) and returns 8; a sibling of the
 * first-context variant with different register addresses and no rounding
 * of the width.
 *
 * Reopen by compiling with the same profile that produces the matching body
 * for the first-context sibling, then address the trailing sync once an
 * instruction-level form for it exists.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef void VOID;
#define NULL ((void *)0)


struct GsDrawEnv1 {
    unsigned long frame1;
    unsigned long frame1addr;
    unsigned long zbuf1;
    unsigned long zbuf1addr;
    unsigned long xyoffset1;
    unsigned long xyoffset1addr;
    unsigned long scissor1;
    unsigned long scissor1addr;
    unsigned long prmodecont;
    unsigned long prmodecontaddr;
    unsigned long colclamp;
    unsigned long colclampaddr;
    unsigned long dthe;
    unsigned long dtheaddr;
    unsigned long test1;
    unsigned long test1addr;
};

#define M2C_SYNC() __builtin_rac5_sync()

extern s16 sceGszbufaddr(s16 psm, s16 w, s16 h);

s32 sceGsSetDefDrawEnv2(struct GsDrawEnv1 *draw, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm) {
    s16 fbw;
    s16 zbp;
    long ofx;
    long ofy;

    fbw = (w >> 6) & 0x3F;
    draw->frame1addr = 0x4D;
    draw->frame1 = ((unsigned long)fbw << 16) | ((unsigned long)(psm & 0xF) << 24);
    draw->zbuf1addr = 0x4F;
    if (ztest == 0) {
        zbp = sceGszbufaddr(psm, w, h);
        draw->zbuf1 = (unsigned long)zbp | ((unsigned long)(zpsm & 0xF) << 24) | ((unsigned long)1 << 32);
    } else {
        zbp = sceGszbufaddr(psm, w, h);
        draw->zbuf1 = (unsigned long)zbp | ((unsigned long)(zpsm & 0xF) << 24);
    }
    draw->xyoffset1addr = 0x19;
    ofx = 2048L - (w >> 1);
    ofy = 2048L - (h >> 1);
    draw->xyoffset1 = ((unsigned long)(ofx << 4)) | (((unsigned long)(ofy << 4)) << 32);
    draw->scissor1addr = 0x41;
    draw->scissor1 = ((unsigned long)(w - 1) << 16) | ((unsigned long)(h - 1) << 48);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont |= 1;
    draw->colclampaddr = 0x46;
    draw->colclamp |= 1;
    draw->dtheaddr = 0x45;
    if (psm & 2) {
        draw->dthe |= 1;
    } else {
        draw->dthe &= ~1ULL;
    }
    draw->test1addr = 0x48;
    if (ztest != 0) {
        draw->test1 = ((unsigned long)(ztest & 3) << 17) | 0x10000;
    } else {
        draw->test1 = 0x30000;
    }
    M2C_SYNC();
    return 8;
}
