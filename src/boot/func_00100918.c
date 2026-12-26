/* func_00100918 -- 116 bytes.
 *
 * Handler of the vertical blank interrupt. Keeps the status word of the
 * graphics processor and, when the game waits for the blank, signals the
 * semaphore of that wait, after it has taken back a signal that is still there.
 * Ends with the wait for the memory accesses and the interrupt switch, as a
 * handler does.
 */

typedef struct {
    int unk_00;
    int level;                      /* 0x04 */
    char pad_08[0x30];
    unsigned long low : 35;         /* 0x38 */
    unsigned long wait_blank : 1;
    unsigned long high : 28;
} SharedState;

/* Waits until every access to memory is done. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Switches the interrupts on. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

extern SharedState D_00206320;
extern volatile unsigned long D_0023DEC0;   /* status of the graphics processor, for the main thread */
extern int D_0019EF24;              /* semaphore of the wait for the blank */
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00190DC0(int);
extern int func_00190D90(int);

static __inline__ unsigned char WaitsForBlank(const SharedState *state)
{
    return state->wait_blank;
}

int func_00100918(void)
{
    func_0019A4F0();
    D_0023DEC0 = *(volatile unsigned long *)0x12001000;
    if (WaitsForBlank(&D_00206320)) {
        func_00190DC0(D_0019EF24);
        func_00190D90(D_0019EF24);
    }
    EeSync();
    EeEnableInterrupts();
    func_0019A540();
    return 0;
}
