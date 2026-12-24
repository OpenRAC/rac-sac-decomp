/* func_00195328 -- 112 bytes.
 *
 * A function of the boot executable at 0x00195328; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates the two semaphores of the file service, each with one free unit,
 * unless the first one exists already.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/fs_ensure_ready_01ED4CE0.c.
 */

typedef struct {
    int count;
    int max_count;
    int initial_count;
    int waiting_threads;
    int attributes;
    const char *name;
} SemaphoreParameters;

extern int D_001D01B0;
extern int D_001D01B4;
extern const char D_00205840[];
extern const char D_00205850[];
extern int func_00190D60(SemaphoreParameters *parameters);

void func_00195328(void)
{
    SemaphoreParameters parameters;
    if (D_001D01B0 == -1) {
        parameters.initial_count = 1;
        parameters.max_count = 1;
        parameters.name = D_00205840;
        D_001D01B0 = func_00190D60(&parameters);
        parameters.name = D_00205850;
        D_001D01B4 = func_00190D60(&parameters);
    }
}
