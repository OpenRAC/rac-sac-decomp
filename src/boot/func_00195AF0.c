/* func_00195AF0 -- 68 bytes.
 *
 * Handler for a file event from the I/O processor: calls the function of the
 * event with its argument and with the global pointer that was saved when the
 * function was registered, then lets interrupts in again. The packet itself is
 * not used.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/0012B020.c (GPL-3.0).
 */

typedef struct FileEvent {
    void (*callback)(void *);
    void *argument;
} FileEvent;

extern void *D_00293000;

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

/* Sets the global pointer, which C cannot name. */
static __inline__ void EeSetGp(void *p)
{
    __asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");
}

/* Loads the global pointer from memory and returns its old value; C cannot name the register. */
static __inline__ void *EeSwapInGp(void **p)
{
    void *old;

    __asm__ __volatile__("move %0,$28\n\tlw $28,%1" : "=&r"(old) : "m"(*p));
    return old;
}

void func_00195AF0(void *packet, FileEvent *event)
{
    void (*callback)(void *) = event->callback;

    if (callback != 0) {
        void *savedGp = EeSwapInGp(&D_00293000);

        callback(event->argument);
        EeSetGp(savedGp);
    }
    EeSync();
    EeEnableInterrupts();
}
