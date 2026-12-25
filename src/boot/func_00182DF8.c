/* func_00182DF8 -- 156 bytes.
 *
 * A function of the boot executable at 0x00182DF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates and starts the thread that runs the disc callback, with the given
 * priority and stack, and returns 1. When the thread exists already it only
 * changes its priority and returns 0.
 */

struct ThreadParam {
    int status;
    void (*entry)(void *argument);
    void *stack;
    int stack_size;
    void *gp;
    int priority;
    int current_priority;
    unsigned int attribute;
    const char *option;             /* 0x20 */
};

extern int D_001CDA54;
extern struct ThreadParam D_0028EC18;
extern const char D_00204540[];
extern void func_00182D28(void *argument);
extern int func_00190B60(struct ThreadParam *param);
extern int func_00190BF0(int thread, int priority);
extern int func_00191EA0(int thread, void *argument);

int func_00182DF8(int priority, void *stack, int stack_size)
{
    int created = 1;

    if (D_001CDA54 == 0) {
        D_0028EC18.stack_size = stack_size;
        D_0028EC18.gp = 0;
        D_0028EC18.entry = func_00182D28;
        D_0028EC18.stack = stack;
        D_0028EC18.priority = priority;
        D_0028EC18.option = D_00204540;
        D_001CDA54 = func_00190B60(&D_0028EC18);
        func_00191EA0(D_001CDA54, 0);
    } else {
        func_00190BF0(D_001CDA54, priority);
        created = 0;
    }
    return created;
}
