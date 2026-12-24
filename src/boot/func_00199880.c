/* func_00199880 -- 520 bytes.
 *
 * A function of the boot executable at 0x00199880; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 7 to the module service with a word that selects the module
 * and up to 252 bytes of arguments. Stores the second reply word and returns
 * the first, or a negative error when the service cannot be reached, has the
 * wrong version or fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifStopModule.c.
 */

typedef signed int s32;
typedef unsigned char u8;

typedef struct {
    s32 f0;
    s32 f4;
    char f8[0xFC];
    char f104[0xFC];
} Type1;

typedef struct {
    char f0[0xFC];
} Type2;

extern Type1 D_00293200;
extern u8 D_00293400[];
extern s32 func_001994B0();
extern s32 func_001995B0();
extern s32 func_00194BF8();
extern void func_00184704(void *, void *, s32);

s32 func_00199880(s32 arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    if (func_001994B0() < 0) {
        return 0xFFFF0000;
    }
    if (func_001995B0() != 0) {
        return 0xFFFEFFFC;
    }
    D_00293200.f0 = arg0;
    if (arg2 != 0) {
        if (arg1 > 0xFC) {
            *(Type2 *)D_00293200.f104 = *(Type2 *)arg2;
            D_00293200.f4 = 0xFC;
        } else {
            func_00184704(D_00293200.f104, (void *)arg2, arg1);
            D_00293200.f4 = arg1;
        }
    } else {
        D_00293200.f4 = 0;
    }
    if (func_00194BF8(D_00293400, 7, 0, &D_00293200, 0x200, &D_00293200, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 var1 = D_00293200.f0;
        *arg3 = D_00293200.f4;
        return var1;
    }
}
