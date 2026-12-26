/* func_00195A50 -- 160 bytes.
 *
 * Sets the function that is called for a file event, with its argument and the
 * global pointer that it needs. Connects the file library first when that has
 * not been done, and turns interrupts off while the values change. Returns the
 * function set before.
 */

typedef void (*FileCallback)(void *argument);

typedef struct FileEvent {
    FileCallback callback;
    void *argument;
} FileEvent;

extern int D_001D01A4;                  /* set when the library is connected */
extern FileEvent D_00292FC0;
extern void *D_00293000;
extern int func_00195A10(int number);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Stores the global pointer, which C cannot name. */
static __inline__ void EeStoreGp(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p));
}

FileCallback func_00195A50(FileCallback callback, void *argument)
{
    FileCallback previous;
    FileEvent *event = &D_00292FC0;
    int enabled;

    func_00195A10(27);
    if (D_001D01A4 == 0) func_00195B38();
    enabled = func_0019A4F0();
    previous = event->callback;
    event->argument = argument;
    event->callback = callback;
    EeStoreGp(&D_00293000);
    if (enabled) func_0019A540();
    func_00195A40();
    return previous;
}
