/* func_00138A30 -- 56 bytes.
 *
 * A function of the boot executable at 0x00138A30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives memory back to the global pool with func_00138FD8. The last argument
 * of that call is 0.
 */

typedef struct Pool Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

extern void func_00138FD8(Pool *pool, void *p, const char *file, int line, unsigned int type);

void func_00138A30(void *p, const char *file, int line)
{
    func_00138FD8(D_001B7E50->pool, p, file, line, 0);
}
