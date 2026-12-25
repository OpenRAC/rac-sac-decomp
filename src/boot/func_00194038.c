/* func_00194038 -- 60 bytes.
 *
 * A function of the boot executable at 0x00194038; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a command packet to the I/O processor from an interrupt handler, with an
 * optional block of data. Returns the transfer number or 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/isceSifSendCmd.c.
 */

extern int func_00193EC0(int command, int mode, void *packet, int packet_size,
                         int source, int destination, int size);

int func_00194038(int command, void *packet, int packet_size, int source, int destination, int size)
{
    return func_00193EC0(command, 1, packet, packet_size, source, destination, size);
}
