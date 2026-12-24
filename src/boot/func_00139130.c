/* func_00139130 -- 28 bytes.
 *
 * A function of the boot executable at 0x00139130; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates memory from a pool with func_00138058, which is asked to clear it.
 */

typedef struct Pool Pool;

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);

void *func_00139130(Pool *pool, int size, const char *file, int line, unsigned int type)
{
    return func_00138058(pool, size, file, line, type, 1);
}
