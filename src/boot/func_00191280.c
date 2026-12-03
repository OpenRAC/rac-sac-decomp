/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/VSync2.c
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


extern s32 func_0019A4F0(void);
extern s32 func_0019A540(void);
extern void func_001910D0(volatile s32 *flag, volatile s64 *result);

s64 func_00191280(void) {
    volatile s32 flag;
    volatile s64 result;

    s32 old;

    flag = 0;
    func_001910D0(&flag, &result);
    old = func_0019A4F0();
    *(volatile u32 *)0x1000F000 = 4;
    __builtin_rac5_sync();
    if (old != 0) {
        func_0019A540();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0 && flag == 0) {
    }
    old = func_0019A4F0();
    *(volatile u32 *)0x1000F000 = 4;
    __builtin_rac5_sync();
    if (old != 0) {
        func_0019A540();
    }
    return result;
}
