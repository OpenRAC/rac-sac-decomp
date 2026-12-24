/* func_00138A68 -- 88 bytes.
 *
 * A function of the boot executable at 0x00138A68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns memory that several users share and counts the new user. The first
 * user has it allocated from the global pool.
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

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);

void *func_00138A68(SharedMemory *self, int size, const char *file, int line)
{
    if (!self->users) {
        self->memory = func_00138058(D_001B7E50->pool, size, file, line, 0, 0);
    }
    self->users++;
    return self->memory;
}
