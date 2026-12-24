/* func_00149F38 -- 284 bytes.
 *
 * A function of the boot executable at 0x00149F38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a thread with one of six priorities, starts it and stores its number.
 * The number of the thread with the name D_00200E60 is also kept in a global.
 * The report callback, if there is one, gets the number and the name.
 * Any other priority leaves the priority field unset, as in the retail code.
 * Returns 0.
 */

typedef struct ThreadParam {
    int status;             /* 0x00 */
    void (*entry)(void *);  /* 0x04 */
    void *stack;            /* 0x08 */
    int stackSize;          /* 0x0C */
    void *gpReg;            /* 0x10 */
    int initPriority;       /* 0x14 */
    int currentPriority;    /* 0x18 */
    unsigned int attr;      /* 0x1C */
    unsigned int option;    /* 0x20 */
} ThreadParam;

typedef struct Globals {
    char pad_00[0x20];
    void (*report)(int a0, int a1, int value, const char *text);    /* 0x20 */
} Globals;

extern Globals *D_001B7E50;
extern int D_001B7E58;
extern char D_0020E0F0[];
extern const char D_00200E60[];
extern int CreateThread(ThreadParam *param);
extern int StartThread(int thread, void *argument);
extern int func_00153490(const char *a, const char *b);

int func_00149F38(const char *name, void (*entry)(void *), void *argument, int priority,
                  void *stack, int stackSize, int *result)
{
    ThreadParam param;
    int thread;

    param.gpReg = D_0020E0F0;
    param.stack = stack;
    param.stackSize = stackSize;
    param.entry = entry;
    param.option = 0;
    switch (priority) {
    case -2:
        param.initPriority = 120;
        break;
    case -1:
        param.initPriority = 110;
        break;
    case 0:
        param.initPriority = 25;
        break;
    case 1:
        param.initPriority = 17;
        break;
    case 2:
        param.initPriority = 10;
        break;
    case 3:
        param.initPriority = 1;
        break;
    }
    thread = CreateThread(&param);
    if (thread > 0) StartThread(thread, argument);
    *result = thread;
    if (!func_00153490(name, D_00200E60)) D_001B7E58 = thread;
    if (D_001B7E50->report) D_001B7E50->report(0, 2, thread, name);
    return 0;
}
