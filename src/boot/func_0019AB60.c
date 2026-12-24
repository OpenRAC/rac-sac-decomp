/* func_0019AB60 -- 72 bytes.
 *
 * A function of the boot executable at 0x0019AB60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts another program. Copies the path and the arguments to the staging
 * area, sets up the address translation again and passes the copies to the
 * kernel.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/LoadExecPS2.c.
 */

typedef struct ExecArguments {
    char *paths[16];
    char strings[0];
} ExecArguments;

extern ExecArguments *D_001D1500;
extern char *func_0019A9D0(const char *path, int count, const char *const *arguments);
extern void func_0019AAE8(void);
extern void func_001909A0(const char *path, int count, char **arguments);

void func_0019AB60(const char *path, int count, const char *const *arguments)
{
    char *staged_path = func_0019A9D0(path, count, arguments);

    func_0019AAE8();
    func_001909A0(staged_path, count, &D_001D1500->paths[1]);
}
