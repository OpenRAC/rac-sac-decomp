/* func_00191DD8 -- 200 bytes.
 *
 * Makes the calling thread wait for the given time: creates a semaphore, sets an
 * alarm that signals it, waits and deletes the semaphore. Returns 0, or an error
 * code when interrupts are off, when there is no semaphore or no alarm.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00127A08.c (GPL-3.0).
 */

#define STATUS_INTERRUPTS 0x10000
#define ERROR_INTERRUPTS_OFF 0x80008008
#define ERROR_NO_SEMAPHORE 0x80008003

typedef struct SemaphoreParams {
    int count;
    int maximum;
    int initial;
    int waiters;
    unsigned int attributes;
    void *option;
} SemaphoreParams;

extern char D_00205570[];
extern int func_00190D60(SemaphoreParams *params);
extern int func_00190D70(int semaphore);
extern int func_00190DA0(int semaphore);
extern int func_0019C030(int high, int time);
extern int func_0019C1E0(int time, void (*callback)(void), int argument);
extern void func_00192018(void);

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

int func_00191DD8(int time)
{
    SemaphoreParams params;
    int semaphore;
    int result;

    if ((EeStatus() & STATUS_INTERRUPTS) == 0) {
        return ERROR_INTERRUPTS_OFF;
    }
    params.maximum = 1;
    params.option = D_00205570;
    params.initial = 0;
    semaphore = func_00190D60(&params);
    if (semaphore < 0) {
        return ERROR_NO_SEMAPHORE;
    }
    result = func_0019C1E0(func_0019C030(0, time), func_00192018, semaphore);
    if (result < 0) {
        func_00190D70(semaphore);
        return result;
    }
    func_00190DA0(semaphore);
    func_00190D70(semaphore);
    return 0;
}
