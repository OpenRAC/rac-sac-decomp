/* func_00181498 -- 140 bytes.
 *
 * A function of the boot executable at 0x00181498; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ends the memory card request that changes the directory. If the caller gave a
 * buffer, copies the name of the previous directory into it, at most 1023
 * characters read through the uncached address, and ends it with a zero. Then
 * signals the semaphore that the wait function of the library waits for.
 * The length is measured twice, because the minimum is a macro that evaluates
 * its argument again.
 */

#define UNCACHED(p) ((char *)((unsigned int)(p) | 0x20000000))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

extern int D_001CD8E8;
extern char D_0028B280[0x400];
extern void *func_00184704(void *, const void *, unsigned int);
extern unsigned int func_00184E98(const char *);
extern int func_00190D90(int);

void func_00181498(char *name)
{
    int length;

    if (name != 0) {
        length = MIN(func_00184E98(UNCACHED(D_0028B280)), 0x3FF);
        func_00184704(name, UNCACHED(D_0028B280), length);
        name[length] = 0;
    }
    func_00190D90(D_001CD8E8);
}
