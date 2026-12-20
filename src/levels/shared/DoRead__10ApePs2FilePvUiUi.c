/* DoRead__10ApePs2FilePvUiUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads from the PS2 file at the given position, retrying the seek and
 * read while the read reports an error.
 */

typedef struct ApePs2File {
    char pad_000[0x118];        /* 0x000 */
    int fd;                     /* 0x118 */
} ApePs2File;

extern int sceLseek(int fd, int offset, int whence);
extern int sceRead(int fd, void *buf, int nbytes);

int DoRead__10ApePs2FilePvUiUi(ApePs2File *self, void *buf, unsigned int nbytes, unsigned int pos)
{
    int result;

    do {
        sceLseek(self->fd, pos, 0);
        result = sceRead(self->fd, buf, nbytes);
    } while (result < 0);
    return result;
}
