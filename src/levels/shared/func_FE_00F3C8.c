/* func_FE_00F3C8 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Comparison of two render callbacks for the sort: the lowest priority number runs first.
 *
 * The second test is always true when it is reached and the compiler removes it. The retail code has a
 * branch where the function without the test is compiled without one.
 */

typedef struct PreRenderCallback {
    void *callback;                         /* 0x00 */
    unsigned int priority;                  /* 0x04 */
    void *data;                             /* 0x08 */
} PreRenderCallback;

int func_FE_00F3C8(const PreRenderCallback *a, const PreRenderCallback *b)
{
    if (a->priority < b->priority) {
        return -1;
    } else if (a->priority >= b->priority) {
        return 1;
    }
    return 0;
}
