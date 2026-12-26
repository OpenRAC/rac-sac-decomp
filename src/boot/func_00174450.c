/* func_00174450 -- 232 bytes.
 *
 * Handler of an answer of the sound processor: copies the received record
 * into the ring of 128 records, counts it and gives the semaphore of the
 * ring one unit. Ends with the wait for the memory accesses and the interrupt
 * switch, as a handler does.
 */

typedef struct {
    int words[24];
} Record;

typedef struct {
    Record ring[128];               /* 0x0000 */
    char pad_3000[0x30F8];
    int semaphore;                  /* 0x60F8 */
    char pad_60FC[0x128];
    volatile int count;             /* 0x6224, also read by the main thread */
} Receiver;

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

extern int func_0015CFD0(void *semaphore, int count);

void func_00174450(const Record *record, Receiver *self)
{
    self->ring[self->count & 0x7F] = *record;
    self->count++;
    func_0015CFD0(&self->semaphore, 1);
    EeSync();
    EeEnableInterrupts();
}
