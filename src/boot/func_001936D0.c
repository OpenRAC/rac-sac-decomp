/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00129458.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;
typedef unsigned long u64;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
typedef s32 (*Write)(void *context, s32 *remaining, s32 character);

extern s32 func_00192910(Write write, void *context, s32 count,
                         const char *format, void *arguments);

s32 func_001936D0(Write write, void *context, s32 *remaining, const char *format, ...)
{
    /* Four remaining eight-byte GPR slots precede the first stack argument. */
    void *arguments = (char *)__builtin_next_arg(format) - 4 * sizeof(u64);
    s32 result = func_00192910(write, context, *remaining, format, arguments);

    *remaining = (s32)((u32)*remaining - (u32)result);
    return result;
}
