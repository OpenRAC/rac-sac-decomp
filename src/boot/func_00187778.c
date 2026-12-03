/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0011EC90.c. */

extern int D_001CF8E4;
extern void __malloc_lock(int reent);
extern void __malloc_unlock(int reent);
extern void *func_0018D978(int reent, unsigned int alignment, unsigned int size);

void *func_00187778(unsigned int alignment, unsigned int size) {
    void *result;

    __malloc_lock(D_001CF8E4);
    result = func_0018D978(D_001CF8E4, alignment, size);
    __malloc_unlock(D_001CF8E4);
    return result;
}
