/* func_FE_0D2BE8 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC4F28.c (commit 3470a58cb).
 */

/*
 * CreateThread receives the memory-card RPC entry, its stack and the ELF
 * global pointer. Retail discards the result of StartThread.
 */
struct MemoryCardThreadParameters {
    unsigned int reserved_00;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned int stack_size;
    unsigned char *global_pointer;
    int initial_priority;
    unsigned int reserved_18[2];
    const char *option;
};

extern void func_FE_0D2B80(void *);
extern unsigned char D_FE_002559D0[];
extern unsigned char _gp[];
extern const char D_FE_0013EE98[];
extern int CreateThread(struct MemoryCardThreadParameters *parameters);
extern int StartThread(int thread, void *argument);

int func_FE_0D2BE8(void)
{
    struct MemoryCardThreadParameters parameters;
    int thread;

    parameters.entry = func_FE_0D2B80;
    parameters.stack = D_FE_002559D0;
    parameters.stack_size = 0x800;
    parameters.global_pointer = _gp;
    parameters.option = D_FE_0013EE98;
    parameters.initial_priority = 0;
    thread = CreateThread(&parameters);
    if (thread < 0)
        return -1;

    StartThread(thread, 0);
    return thread;
}
