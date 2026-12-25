/* func_0019C680 -- 84 bytes.
 *
 * A function of the boot executable at 0x0019C680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Removes a reboot handler from a table. A number with the top bit set selects
 * the system's table of 32, any other the program's own. Returns 0, or -105
 * when the number is outside the table.
 */

typedef struct {
    void (*function)(void *argument, int mode);
    void *argument;
    void *global_pointer;
    int reserved;
} RebootHandler;

extern RebootHandler *D_001D1180;   /* handlers of the program */
extern int D_001D1184;              /* their count */
extern RebootHandler D_002958C8[32]; /* handlers of the system */

int func_0019C680(unsigned int index)
{
    RebootHandler *table;
    unsigned int count;

    if ((int)index < 0) {
        index &= 0x7FFFFFFF;
        table = D_002958C8;
        count = 32;
    } else {
        table = D_001D1180;
        count = D_001D1184;
    }
    if (index >= count) {
        return -105;
    }
    table[index].function = 0;
    return 0;
}
