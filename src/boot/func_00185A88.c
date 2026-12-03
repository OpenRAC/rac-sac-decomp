/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0011C750.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

/* Reference: OpenRAC/rac2-decomp @ 99f35ac2c084fc59cdf3d631f8f960a825e7a49c; func_L08_0033CD18 (src/levels/shared/L08_002F2D10.c).
 * Independently reconstructed and checked against RAC4 PAL retail. */
extern s32 func_0018A2F0(void *stream, const char *format, void *arguments);

/* The compiler supplies the R5900 variadic save area. The worker consumes its
 * integer-register slots; the ABI places these 0x30 below next_arg here. */
s32 func_00185A88(void *stream, const char *format, ...)
{
    return func_0018A2F0(stream, format, (char *)__builtin_next_arg(format) - 0x30);
}
