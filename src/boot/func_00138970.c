/* func_00138970 -- 60 bytes.
 *
 * A function of the boot executable at 0x00138970; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates memory from the global pool with func_00138058. The last two
 * arguments of that call are 0.
 */

typedef struct Pool Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);

void *func_00138970(int size, const char *file, int line)
{
    return func_00138058(D_001B7E50->pool, size, file, line, 0, 0);
}
