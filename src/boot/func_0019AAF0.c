/* func_0019AAF0 -- 112 bytes.
 *
 * A function of the boot executable at 0x0019AAF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a program that is already in memory. Copies an empty program name and
 * the arguments to the staging area, sets up the address translation again and
 * passes the entry point, the global pointer and the copied arguments to the
 * kernel.
 */

typedef struct ExecArguments {
    char *paths[16];
    char strings[0];
} ExecArguments;

extern ExecArguments *D_001D1500;
extern const char D_00205B50[];
extern char *func_0019A9D0(const char *path, int count, const char *const *arguments);
extern void func_0019AAE8(void);
extern int func_001909B0(void *entry, void *global_pointer, int count, char **arguments);

int func_0019AAF0(void *entry, void *global_pointer, int count, const char *const *arguments)
{
    func_0019A9D0(D_00205B50, count, arguments);
    func_0019AAE8();
    return func_001909B0(entry, global_pointer, count, &D_001D1500->paths[1]);
}
