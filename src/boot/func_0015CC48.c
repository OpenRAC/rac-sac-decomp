/* func_0015CC48 -- 224 bytes.
 *
 * A function of the boot executable at 0x0015CC48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stops the thread of the object: clears the running mark, wakes the thread,
 * waits until it has ended, then deletes the two semaphores and the thread
 * and frees the stack. Returns 0, also if the thread is not running, or the
 * error of the first call that failed.
 */

typedef struct Memory {
    int unk_00;
    void *pool;
} Memory;

typedef struct Thread {
    char pad_000[0x104];
    int handle;
    int running;
    void *argument;
    void *stack;
    void *wake;
    void *done;
} Thread;

extern Memory *D_001B7E50;
extern char D_002017A8[];
extern int func_0014A340(void **semaphore);
extern int func_0014A498(void *semaphore, int flag);
extern int func_0014A468(void *semaphore);
extern int func_0014A400(void *semaphore);
extern int func_0014A058(int thread);
extern void func_00138FD8(void *pool, void *memory, const char *file, int line, int flags);

int func_0015CC48(Thread *self)
{
    int result;

    if (!self->running) return 0;
    result = func_0014A340(&self->done);
    if (result) return result;
    self->running = 0;
    if (self->wake) {
        result = func_0014A498(self->wake, 0);
        if (result) return result;
    }
    result = func_0014A468(self->done);
    if (result) return result;
    if (self->wake) {
        result = func_0014A400(self->wake);
        if (result) return result;
        self->wake = 0;
    }
    result = func_0014A400(self->done);
    if (result) return result;
    self->done = 0;
    result = func_0014A058(self->handle);
    if (result) return result;
    self->handle = 0;
    if (self->stack) {
        func_00138FD8(D_001B7E50->pool, self->stack, D_002017A8, 315, 0);
        self->stack = 0;
    }
    return 0;
}
