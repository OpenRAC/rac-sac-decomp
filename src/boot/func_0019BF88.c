/* func_0019BF88 -- 168 bytes.
 *
 * A function of the boot executable at 0x0019BF88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts bus clock ticks (147456000 per second) to seconds and microseconds;
 * either pointer may be 0.
 */

#define BUS_CLOCK 147456000u

void func_0019BF88(unsigned long ticks, int *sec, int *usec)
{
    int seconds = ticks / BUS_CLOCK;

    if (sec != 0) {
        *sec = seconds;
    }
    if (usec != 0) {
        *usec = (ticks - (unsigned long)(unsigned int)seconds * BUS_CLOCK) * 1000000 / BUS_CLOCK;
    }
}
