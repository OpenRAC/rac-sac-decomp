/* func_00193758 -- 72 bytes.
 *
 * A function of the boot executable at 0x00193758; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Formats text into a buffer of the given size. Returns the count that the
 * formatter returned.
 */

typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_00192910(FormatOutput output, void *context, unsigned int remaining, const char *format, char *args);
extern int func_00193628(void *context, unsigned int *remaining, int ch);

int func_00193758(char *buffer, unsigned int size, const char *format, ...)
{
    char *output = buffer;
    /* Five eight-byte argument slots precede the first stack argument. */
    char *args = (char *)__builtin_next_arg(format) - 5 * 8;

    return func_00192910(func_00193628, &output, size, format, args);
}
