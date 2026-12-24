/* func_00192670 -- 52 bytes.
 *
 * A function of the boot executable at 0x00192670; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes one character to the serial port. A line feed is sent as a carriage
 * return followed by a line feed.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED2308.c.
 */

extern int func_00192588(int ch);

void func_00192670(int ch)
{
    if (ch == '\n') {
        func_00192588('\r');
        func_00192588('\n');
    } else {
        func_00192588(ch);
    }
}
