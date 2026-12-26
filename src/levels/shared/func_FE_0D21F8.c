/* func_FE_0D21F8 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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

extern int D_FE_0010A908;
extern char D_FE_00252880[0x400];
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern int iSignalSema(int);

void func_FE_0D21F8(char *name)
{
    int length;

    if (name != 0) {
        length = MIN(strlen(UNCACHED(D_FE_00252880)), 0x3FF);
        memcpy(name, UNCACHED(D_FE_00252880), length);
        name[length] = 0;
    }
    iSignalSema(D_FE_0010A908);
}
