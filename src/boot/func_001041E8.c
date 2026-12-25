/* func_001041E8 -- 228 bytes.
 *
 * A function of the boot executable at 0x001041E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the game thread: ends and deletes the previous thread, fills the stack
 * with a pattern, creates a thread of priority 45 at func_00104520 and starts it
 * with the global state as argument. Prints a message when either fails. Always
 * returns 0.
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

typedef struct {
    int unk_00;
    int level;                  /* 0x04 */
    int previous_level;         /* 0x08 */
    char pad_0C[0x0C];
    int level_state;            /* 0x18 */
    char pad_1C[0x14];
    int flags;                  /* 0x30 */
} Globals;

extern Globals D_00206320;
extern int D_001AAE7C;                      /* thread */
extern const char D_001FB680[];             /* "mcp: Error starting launchThread\n" */
extern const char D_001FB6A8[];             /* "mcp: Error creating game thread\n" */
extern char D_0020E0F0[];
extern char D_0027E480[];                   /* stack */
extern int func_00100A18(void);
extern void func_00104520(void *arg);
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_00186368(const char *format, ...);
extern int func_00190B60(ThreadParam *param);
extern int func_00190B70(int thread);
extern int func_00190BB0(int thread);
extern int func_00191EA0(int thread, void *arg);

int func_001041E8(void)
{
    ThreadParam param;
    int thread;

    if (D_001AAE7C != 0) {
        func_00190BB0(D_001AAE7C);
        func_00190B70(D_001AAE7C);
    }
    D_001AAE7C = 0;
    func_001848AC(D_0027E480, 0xA5, 0x8000);
    param.entry = func_00104520;
    param.stack = D_0027E480;
    param.stack_size = 0x8000;
    param.gp = D_0020E0F0;
    param.priority = 45;
    thread = func_00190B60(&param);
    D_001AAE7C = thread;
    if (thread != 0) {
        if (func_00191EA0(thread, &D_00206320) == -1) {
            func_00186368(D_001FB680);
            return 0;
        }
    } else {
        func_00186368(D_001FB6A8);
        return 0;
    }
    func_00100A18();
    return 0;
}
