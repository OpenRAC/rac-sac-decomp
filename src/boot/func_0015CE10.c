/* func_0015CE10 -- 412 bytes.
 *
 * A function of the boot executable at 0x0015CE10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the thread of the object. Keeps the callback, its argument and the
 * sleep time, creates the semaphore if one is wanted, stores the name (or the
 * text at D_002017A0) and allocates a stack aligned to 16 bytes when none is
 * given. Then it starts func_0015CAC0 as a thread and waits until the thread
 * has marked itself as running. Returns 0, 37 for a priority outside -2 to 3,
 * 43 if memory runs out, or the error of the call that failed.
 * The switch gives each valid priority its own value again; the retail code
 * does this too.
 */

typedef struct Memory {
    int unk_00;
    void *pool;             /* 0x04 */
} Memory;

typedef struct Thread {
    int unk_000;
    char name[0x100];       /* 0x004 */
    int handle;             /* 0x104 */
    int running;            /* 0x108 */
    void *argument;         /* 0x10C */
    void *stack;            /* 0x110 */
    void *wake;             /* 0x114 */
    void *done;             /* 0x118 */
    int (*callback)(void *argument); /* 0x11C */
    int sleepTime;          /* 0x120 */
} Thread;

extern Memory *D_001B7E50;
extern const char D_002017A0[];
extern const char D_002017A8[];
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_00149E38(unsigned int milliseconds);
extern int func_00149F38(const char *name, void (*entry)(Thread *), void *argument, int priority,
                         void *stack, int stackSize, int *handle);
extern int func_0014A340(void **semaphore);
extern char *func_001532E8(char *to, const char *from);
extern char *func_00153328(char *to, const char *from, int count);
extern void func_0015CAC0(Thread *self);

int func_0015CE10(Thread *self, const char *name, int (*callback)(void *), void *argument,
                  int priority, void *stack, int stackSize, int useSemaphore, int sleepTime)
{
    int level;
    int result;

    self->callback = callback;
    self->argument = argument;
    self->sleepTime = sleepTime;
    self->running = 0;
    if (useSemaphore) {
        result = func_0014A340(&self->wake);
        if (result) return result;
    }
    switch (priority) {
    case -2:
        level = -2;
        break;
    case -1:
        level = -1;
        break;
    case 0:
        level = 0;
        break;
    case 1:
        level = 1;
        break;
    case 2:
        level = 2;
        break;
    case 3:
        level = 3;
        break;
    default:
        return 37;
    }
    if (name) {
        func_00153328(self->name, name, sizeof(self->name));
    } else {
        func_001532E8(self->name, D_002017A0);
    }
    if (!stack) {
        stack = self->stack = func_00139130(D_001B7E50->pool, stackSize + 16, D_002017A8, 213, 0);
        if (!stack) return 43;
        stack = (void *)(((unsigned int)stack + 15) & ~15u);
    }
    result = func_00149F38(name, func_0015CAC0, self, level, stack, stackSize, &self->handle);
    if (result) return result;
    while (!self->running) func_00149E38(1);
    return 0;
}
