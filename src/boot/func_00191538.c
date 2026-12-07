/* Adapted from OpenRAC/rac3-decomp b3dc80785e74, src/boot_elf/core/11F2A0.c. */

typedef signed int s32;

extern void func_0019ABA8(s32);
s32 func_00191538(s32 a, s32 b) {
    if (a == 1) {
        func_0019ABA8(b);
    }
    return 0;
}
