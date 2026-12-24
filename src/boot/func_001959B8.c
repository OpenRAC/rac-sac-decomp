/* func_001959B8 -- 84 bytes.
 *
 * A function of the boot executable at 0x001959B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates the semaphore that guards the file calls, unless it exists already.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED52F8.c.
 */

struct FileIoSemaphore {
    int count;
    int max_count;
    int initial_count;
    int wait_threads;
    int attributes;
    const char *name;
};

extern int D_001D01AC;
extern const char D_002058C8[];
extern int func_00190D60(struct FileIoSemaphore *);

void func_001959B8(void)
{
    struct FileIoSemaphore sema;

    if (D_001D01AC == -1) {
        sema.initial_count = 1;
        sema.name = D_002058C8;
        sema.max_count = 1;
        D_001D01AC = func_00190D60(&sema);
    }
}
