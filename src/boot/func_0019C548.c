/* func_0019C548 -- 124 bytes.
 *
 * A function of the boot executable at 0x0019C548; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the table of reboot handlers and its length with interrupts disabled,
 * clears the table and returns the old one.
 */

typedef struct {
    void (*function)(void *argument, int mode);
    void *argument;
    void *global_pointer;
    int reserved;
} RebootHandler;

extern RebootHandler *D_001D1180;   /* handlers of the program */
extern int D_001D1184;              /* their count */
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void *func_001848AC(void *destination, int value, unsigned int size);

RebootHandler *func_0019C548(RebootHandler *table, int count)
{
    int enabled = func_0019A4F0();
    RebootHandler *old = D_001D1180;

    D_001D1180 = table;
    D_001D1184 = count;
    func_001848AC(table, 0, count * sizeof(RebootHandler));
    if (enabled) {
        func_0019A540();
    }
    return old;
}
