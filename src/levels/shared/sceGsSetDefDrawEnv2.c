/* sceGsSetDefDrawEnv2 -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the drawing environment of the second context (frame, depth buffer, offset,
 * scissor, clamping, dithering and test registers) for a frame size and pixel
 * formats, and returns the number of registers, 8. The frame width is not rounded
 * up, unlike in sceGsSetDefDrawEnv.
 *
 * The depth buffer address is computed by the same call in both branches of the
 * depth test, as the game does.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/sceGsSetDefDrawEnv.c.
 */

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

extern short sceGszbufaddr(short psm, short w, short h);

int sceGsSetDefDrawEnv2(struct GsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm) {
    short fbw;
    short zbp;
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
    __builtin_rac5_sync();
    return 8;
}
