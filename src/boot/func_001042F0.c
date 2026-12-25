/* func_001042F0 -- 208 bytes.
 *
 * A function of the boot executable at 0x001042F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the thread that loads the level module: fills the stack with a pattern,
 * ends and deletes the previous thread, creates a thread of priority 44 at
 * func_001043C0 and starts it. Returns 1, or 0 with a message when the thread
 * cannot be created or started.
 */

typedef struct {
    int status;
    void (*entry)(void *arg);   /* 0x04 */
    void *stack;                /* 0x08 */
    int stack_size;             /* 0x0C */
    void *gp;                   /* 0x10 */
    int priority;               /* 0x14 */
    int reserved[6];
} ThreadParam;

extern int D_001AAE7C;                      /* thread */
extern const char D_001FB680[];             /* "mcp: Error starting launchThread\n" */
extern const char D_001FB6D0[];             /* "mcp: Error creating launchThread\n" */
extern char D_0020E0F0[];
extern char D_0027E480[];                   /* stack */
extern void func_001043C0(void *arg);
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_00186368(const char *format, ...);
extern int func_00190B60(ThreadParam *param);
extern int func_00190B70(int thread);
extern int func_00190BB0(int thread);
extern int func_00191EA0(int thread, void *arg);

int func_001042F0(void)
{
    ThreadParam param;
    int thread;

    func_001848AC(D_0027E480, 0xA5, 0x8000);
    param.entry = func_001043C0;
    param.stack = D_0027E480;
    param.stack_size = 0x8000;
    param.gp = D_0020E0F0;
    param.priority = 44;
    if (D_001AAE7C != 0) {
        func_00190BB0(D_001AAE7C);
        func_00190B70(D_001AAE7C);
        D_001AAE7C = 0;
    }
    thread = func_00190B60(&param);
    D_001AAE7C = thread;
    if (thread > 0) {
        if (func_00191EA0(thread, 0) == -1) {
            func_00186368(D_001FB680);
            return 0;
        }
    } else {
        func_00186368(D_001FB6D0);
        return 0;
    }
    return 1;
}
