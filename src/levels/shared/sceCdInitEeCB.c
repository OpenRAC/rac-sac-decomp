/* sceCdInitEeCB -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates and starts the callback thread and returns 1. If the thread already
 * exists, only changes its priority and returns 0.
 */

struct ThreadParam {
    int status;
    void (*entry)();
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    const char *option;
};

extern int D_FE_0010AA54;
extern struct ThreadParam D_FE_00256218;
extern const char D_FE_0013EED8[];
extern void _sceCd_cbLoop();
extern int CreateThread(struct ThreadParam *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);

int sceCdInitEeCB(int priority, void *stack, int size)
{
    int result = 1;

    if (D_FE_0010AA54 == 0) {
        D_FE_00256218.stackSize = size;
        D_FE_00256218.gpReg = 0;
        D_FE_00256218.entry = _sceCd_cbLoop;
        D_FE_00256218.stack = stack;
        D_FE_00256218.initPriority = priority;
        D_FE_00256218.option = D_FE_0013EED8;
        D_FE_0010AA54 = CreateThread(&D_FE_00256218);
        StartThread(D_FE_0010AA54, 0);
    } else {
        ChangeThreadPriority(D_FE_0010AA54, priority);
        result = 0;
    }
    return result;
}
