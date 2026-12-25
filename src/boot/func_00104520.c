/* func_00104520 -- 32 bytes.
 *
 * Passes the shared state of the program to a function that the boot executable
 * does not define itself; the call goes to address 0 as long as no module
 * supplies it.
 */

extern char D_00206320[];
extern void func_00000000(void *state) __attribute__((weak));

void func_00104520(void)
{
    func_00000000(D_00206320);
}
