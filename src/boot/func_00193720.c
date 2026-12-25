/* func_00193720 -- 56 bytes.
 *
 * A function of the boot executable at 0x00193720; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Formats text into a buffer of the given size from a list of arguments. Returns
 * the count that the formatter returned.
 */

typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_00192910(FormatOutput output, void *context, unsigned int remaining, const char *format, char *args);
extern int func_00193628(void *context, unsigned int *remaining, int ch);

int func_00193720(char *buffer, unsigned int size, const char *format, char *args)
{
    char *output = buffer;

    return func_00192910(func_00193628, &output, size, format, args);
}
