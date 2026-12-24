/* func_00149D48 -- 116 bytes.
 *
 * A function of the boot executable at 0x00149D48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the position of a file; one that is not a multiple of 2048 prints a
 * message. For a file that is not on the disc the position comes from
 * func_00196440, and a negative one is not stored. Returns 37 without a file,
 * otherwise 0.
 */

typedef struct CdFile {
    unsigned int sector;    /* 0x00 */
    unsigned int size;      /* 0x04 */
    char name[16];          /* 0x08 */
    unsigned char date[8];  /* 0x18 */
    unsigned int flag;      /* 0x20 */
} CdFile;

typedef struct File {
    union {
        CdFile *cd;
        int descriptor;
    } handle;               /* 0x00 */
    unsigned int position;  /* 0x04 */
    int on_cd;              /* 0x08 */
    unsigned int size;      /* 0x0C */
} File;

extern const char D_00200E18[];
extern int func_00186368(const char *format, ...);
extern int func_00196440(int descriptor, int offset, int whence);

int func_00149D48(File *file, unsigned int position)
{
    int result;

    if (!file) return 37;
    if (position & 2047) func_00186368(D_00200E18, position);
    if (file->on_cd) result = position;
    else result = func_00196440(file->handle.descriptor, position, 0);
    if (result >= 0) file->position = result;
    return 0;
}
