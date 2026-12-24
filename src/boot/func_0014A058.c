/* func_0014A058 -- 172 bytes.
 *
 * A function of the boot executable at 0x0014A058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets an alarm with func_00190AE0 for the time 313 and waits for its semaphore,
 * which is created on the first call. Then calls func_00190BB0 and func_00190B70
 * with the thread and prints a message if the second one returns another number.
 * Returns 0.
 */

typedef struct SemaParam {
    int count;              /* 0x00 */
    int max_count;          /* 0x04 */
    int init_count;         /* 0x08 */
    int wait_threads;       /* 0x0C */
    unsigned int attr;      /* 0x10 */
    unsigned int option;    /* 0x14 */
} SemaParam;

extern int D_001B7E64;
extern int D_0028A008;
extern int D_0028A00C;
extern void func_0014A4F0(int alarm, unsigned short time, void *argument);
extern int func_00190D60(SemaParam *param);
extern int func_00190AE0(unsigned short time, void (*handler)(int, unsigned short, void *), void *argument);
extern int func_00190DA0(int semaphore);
extern int func_00190BB0(int thread);
extern int func_00190B70(int thread);
extern int func_00186368(const char *format, ...);
extern const char D_00200E88[];

int func_0014A058(int thread)
{
    int result;

    if (D_001B7E64) {
        SemaParam param;

        param.max_count = 1;
        param.init_count = 0;
        param.option = 0;
        D_0028A008 = func_00190D60(&param);
        D_001B7E64 = 0;
    }
    D_0028A00C = func_00190AE0(313, func_0014A4F0, (void *)D_0028A008);
    func_00190DA0(D_0028A008);
    func_00190BB0(thread);
    result = func_00190B70(thread);
    if (result != thread) func_00186368(D_00200E88, result);
    return 0;
}
