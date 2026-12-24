/* func_00174948 -- 60 bytes.
 *
 * A function of the boot executable at 0x00174948; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends the value to port 0 as a command of type 3 and waits for the answer.
 * Returns the result of the command.
 */

extern int func_00174988(int port, int type, void *data, int size, void *source,
                         void *destination, int length, int wait);

int func_00174948(int value)
{
    return func_00174988(0, 3, &value, 4, 0, 0, 0, 1);
}
