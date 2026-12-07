/* SCUS_976.23 0x00192588, sdk991111-ee-sdk-as:-O2 -G0.
 * First differing byte at 0x001925B8 (60 bytes linked).
 * The output store uses volatile MMIO. The original schedules it in the return delay slot; the source uses a normal C store to the volatile register.
 */

/* Adapted from OpenRAC/rac1-decomp 84bd565ff5d0, src/core/kernel/kprintf.c. */

int func_00192588(int character) {
    volatile unsigned int *const status = (volatile unsigned int *)0x1000F130;
    volatile unsigned char *const transmit = (volatile unsigned char *)0x1000F180;

    while (*status & 0x8000)
        ;
    *transmit = (unsigned char)character;
    return character;
}
