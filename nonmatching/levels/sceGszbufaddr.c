/* sceGszbufaddr -- 200 bytes. FE.REL 0x0C7868 (31 placements).
 *
 * Not a match under AGENTS.md. Profile sdk991111:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: disguised expression:: if ((*(u64 *)gp & 0x0000FFFF0000FFFFULL)
 * == 1) reads two s16 fields through a masked 64-bit load. Without it:
 * first difference at body byte 0x82, 17 word(s) differ; object.text is 196
 * bytes, the body is 200 (gp->sceGsInterMode == 1 && gp->sceGsFFMode == 0).
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceGszbufaddr.c (commit
 * 3470a58cb).
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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

typedef struct {
    s16 sceGsInterMode;
    s16 sceGsOutMode;
    s16 sceGsFFMode;
    s16 sceGsVersion;
    volatile s32 (*sceGsVSCfunc)(s32);
    s32 sceGsVSCid;
} sceGsGParam;

extern sceGsGParam *sceGsGetGParam(void);

s16 sceGszbufaddr(s16 psm, s16 w, s16 h) {
    sceGsGParam *gp;
    s32 fw;
    s32 fh;

    gp = sceGsGetGParam();
    fw = (w + 63) / 64;
    if (psm & 2) {
        fh = (h + 63) / 64;
    } else {
        fh = (h + 31) / 32;
    }
    if ((*(u64 *)gp & 0x0000FFFF0000FFFFULL) == 1) {
        return fw * fh;
    }
    return fw * fh * 2;
}
