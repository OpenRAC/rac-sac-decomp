/* func_00149C98 -- 164 bytes.
 *
 * A function of the boot executable at 0x00149C98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a file and releases its object. A file on the disc only has its disc
 * entry released; any other one is closed with func_001962C8. Returns 37 without
 * a file, otherwise 0.
 */

typedef struct Pool Pool;

typedef struct System {
    int unk_00;
    Pool *pool;             /* 0x04 */
} System;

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

extern System *D_001B7E50;
extern const char D_00200AD0[];
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern int func_001962C8(int descriptor);

int func_00149C98(File *file)
{
    if (!file) return 37;
    if (file->on_cd && file->handle.cd) {
        func_00138FD8(D_001B7E50->pool, file->handle.cd, D_00200AD0, 403, 0);
    } else {
        func_001962C8(file->handle.descriptor);
    }
    func_00138FD8(D_001B7E50->pool, file, D_00200AD0, 414, 0);
    return 0;
}
