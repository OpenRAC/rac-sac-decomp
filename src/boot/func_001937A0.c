/* func_001937A0 -- 112 bytes.
 *
 * A function of the boot executable at 0x001937A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prints a formatted text from a list of arguments with interrupts disabled. The
 * output function does not read the context word, which is set to zero.
 */

typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_00192910(FormatOutput output, void *context, unsigned int remaining, const char *format, char *args);
extern int func_00193680(void *context, unsigned int *remaining, int ch);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_001937A0(const char *format, char *args)
{
    int context = 0;
    int enabled = func_0019A4F0();

    func_00192910(func_00193680, &context, 0xFFFFFFFFu, format, args);
    if (enabled != 0)
        func_0019A540();
}
