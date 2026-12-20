/* func_FE_0C7380 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9C530.c (commit 3470a58cb).
 */

extern const unsigned char D_FE_0013E170[];
extern int sceOpen(const unsigned char *, int, ...);
extern int sceRead(int, void *, unsigned int);
extern int sceClose(unsigned int);
extern int atoi(const char *);

int func_FE_0C7380(void)
{
    char buffer[256];
    int fd = sceOpen(D_FE_0013E170, 1);
    unsigned int length;
    char *cursor;

    if (fd < 0)
        return -1;

    /* The return from the one-byte read is ignored by the original. */
    length = 0;
    cursor = buffer;
    for (; length < sizeof(buffer); ++length) {
        sceRead(fd, cursor, 1);
        if (*cursor++ == '\0')
            break;
    }
    sceClose(fd);
    return atoi(buffer + (length - 9)) > 20010608;
}

/*
 * Returns -1 on open failure. Otherwise it uses the same descriptor for each
 * one-byte read and closes it once, before parsing at the count minus nine.
 * The original ignores read and close status. Short input can address before
 * the array and a read failure can leave an uninitialized byte.
 * The read-only open supplies two arguments. The original sceOpen sends the
 * incidental word left by the display caller in its request's mode field.
 * The disc's ROM driver tests the read-only flags and ignores that field.
 */
