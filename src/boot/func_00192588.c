/* func_00192588 -- 56 bytes.
 *
 * A function of the boot executable at 0x00192588; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Waits until bit 0x8000 of the serial status register is clear, writes the
 * low byte of the argument to the serial output register and returns the
 * argument.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED2220.c.
 */

#define SERIAL_STATUS (*(volatile unsigned int *)0x1000F130)
#define SERIAL_OUTPUT (*(volatile unsigned char *)0x1000F180)

int func_00192588(int ch)
{
    while (SERIAL_STATUS & 0x8000)
        ;
    SERIAL_OUTPUT = ch;
    return ch;
}
