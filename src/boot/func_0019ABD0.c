/* func_0019ABD0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0019ABD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Leaves the program for the system menu. Copies an empty program name and the
 * arguments to the staging area, sets up the address translation again and
 * passes the copied arguments to the kernel.
 */

typedef struct ExecArguments {
    char *paths[16];
    char strings[0];
} ExecArguments;

extern ExecArguments *D_001D1500;
extern const char D_00205B50[];
extern char *func_0019A9D0(const char *path, int count, const char *const *arguments);
extern void func_0019AAE8(void);
extern void func_00191180(int count, char **arguments);

void func_0019ABD0(int count, const char *const *arguments)
{
    func_0019A9D0(D_00205B50, count, arguments);
    func_0019AAE8();
    func_00191180(count, &D_001D1500->paths[1]);
}
