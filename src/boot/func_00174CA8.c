/* func_00174CA8 -- 60 bytes.
 *
 * A function of the boot executable at 0x00174CA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the memory of the object back to the global pool. Returns 0.
 */

typedef struct Memory {
    int unk_00;
    void *pool;         /* 0x04 */
} Memory;

extern Memory *D_001B7E50;
extern const char D_00203758[]; /* "../src/fmod_output.cpp" */
extern void func_00138FD8(void *pool, void *memory, const char *file, int line, int flags);

int func_00174CA8(void *self)
{
    func_00138FD8(D_001B7E50->pool, self, D_00203758, 85, 0);
    return 0;
}
