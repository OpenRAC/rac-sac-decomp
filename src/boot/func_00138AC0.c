/* func_00138AC0 -- 96 bytes.
 *
 * A function of the boot executable at 0x00138AC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes one user off shared memory. When no user is left, gives the memory
 * back to the global pool.
 */

typedef struct Pool Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

typedef struct SharedMemory {
    void *memory;    /* 0x00 */
    int users;       /* 0x04 */
} SharedMemory;

extern void func_00138FD8(Pool *pool, void *p, const char *file, int line, unsigned int type);

void func_00138AC0(SharedMemory *self, const char *file, int line)
{
    if (self->users) {
        self->users--;
        if (self->users) return;
    }
    if (self->memory) {
        func_00138FD8(D_001B7E50->pool, self->memory, file, line, 0);
        self->memory = 0;
    }
}
