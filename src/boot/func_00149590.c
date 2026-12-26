/* func_00149590 -- 1164 bytes.
 *
 * FMOD_OS_File_Open in the table of names of the executable. Opens a file for
 * reading. A name that starts with "CDROM" is looked up on the
 * disc, with backslashes, in capitals and with a version number at the end; any
 * other name is opened on the host. Waits up to 2000 milliseconds for the drive
 * and tries the search five times, with a message for each failure. Returns the
 * file and its size, or an error: 37 for a name without a device, 43 without
 * memory, 19, 21 or 23 when the file cannot be opened.
 */

#define PATH_SIZE 256
#define NOT_READY 6
#define READY 2
#define WAIT_STEP 5
#define WAIT_LIMIT 2000
#define ATTEMPT_COUNT 5

typedef struct Pool Pool;

typedef struct Global {
    int unk_00;
    Pool *pool;                 /* 0x04 */
} Global;

typedef struct DiscFile {
    unsigned int sector;        /* 0x00 */
    unsigned int size;          /* 0x04 */
    char name[16];              /* 0x08 */
    unsigned char date[8];      /* 0x18 */
    unsigned int flags;         /* 0x20 */
} DiscFile;                     /* 0x24 */

typedef struct File {
    union {
        int descriptor;
        DiscFile *disc;
    } handle;                   /* 0x00 */
    int position;               /* 0x04 */
    int onDisc;                 /* 0x08 */
    unsigned int size;          /* 0x0C */
} File;                         /* 0x10 */

extern Global *D_001B7E50;
extern const char D_00200AD0[]; /* "src/fmod_os_misc.cpp" */
extern const char D_00200AE8[]; /* "CDROM" */
extern const char D_00200AF0[]; /* ";1" */
extern const char D_00200AF8[]; /* "host" */
extern const char D_00200B00[]; /* "host0:" */
extern const char D_00200B08[]; /* "FMOD : FILE ERROR!!!  CDVD - Disk is damaged ..." */
extern const char D_00200B68[]; /* "Unknown Error" */
extern const char D_00200B78[]; /* "sceCdGetError() function issue failed" */
extern const char D_00200BA0[]; /* "File not found" */
extern const char D_00200BB0[]; /* "Abort command received" */
extern const char D_00200BC8[]; /* "Processing command" */
extern const char D_00200BE0[]; /* "Not appropriate for disc in drive" */
extern const char D_00200C08[]; /* "Sector position is abnormal" */
extern const char D_00200C28[]; /* "Problem occurred during read" */
extern const char D_00200C48[]; /* "Cover opened during playback" */
extern const char D_00200C68[]; /* "Read command issue failed" */
extern const char D_00200C88[]; /* "FMOD - FMODFile_Open : ERROR - %s.  %s, Attempt %d / %d\n" */

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern int func_00149E38(unsigned int milliseconds);
extern int func_001532B0(const char *text);
extern char *func_001532E8(char *to, const char *from);
extern char *func_00153360(char *to, const char *from);
extern char *func_00153450(char *text);
extern int func_00153550(const char *a, const char *b, int count);
extern char *func_001535C0(const char *text, int character);
extern char *func_00153620(char *text, const char *part);
extern int func_00183528(DiscFile *file, const char *name);
extern int func_00183738(int mode);
extern int func_00183F50(int mode);
extern int func_00184410(void);
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_00186368(const char *format, ...);
extern int func_00196038(const char *name, int flags, ...);
extern int func_00196440(int descriptor, int offset, int origin);

int func_00149590(const char *name, const char *mode, int argument2, unsigned int *size, File **out)
{
    char path[PATH_SIZE];
    File *file;

    if (!func_001535C0(mode, 'r')) return 37;
    file = func_00138058(D_001B7E50->pool, sizeof(File), D_00200AD0, 222, 0, 0);
    if (!file) return 43;
    file->handle.descriptor = 0;
    file->position = 0;
    file->onDisc = 0;
    func_001532E8(path, name);
    if (!func_00153550(path, D_00200AE8, 5)) {
        int length;
        int i;

        length = func_001532B0(path);
        file->onDisc = 1;
        for (i = 0; i < length; i++) {
            if (path[i] == '/') path[i] = '\\';
        }
        func_00153450(path);
        func_001532E8(path, func_001535C0(path, ':') + 1);
        if (!func_00153620(path, D_00200AF0)) func_00153360(path, D_00200AF0);
    } else if (func_00153550(name, D_00200AF8, 4)) {
        func_001532E8(path, D_00200B00);
        func_00153360(path, name);
    }
    if (file->onDisc) {
        DiscFile *disc;
        int attempt = 0;
        int waited = 0;
        int status;

        disc = func_00138058(D_001B7E50->pool, sizeof(DiscFile), D_00200AD0, 274, 0, 0);
        if (!disc) {
            func_00138FD8(D_001B7E50->pool, file, D_00200AD0, 277, 0);
            return 43;
        }
        func_001848AC(disc, 0, sizeof(DiscFile));

retry:
        do {
            status = func_00183F50(1);
            if (status != READY) {
                func_00149E38(WAIT_STEP);
                waited += WAIT_STEP;
                if (waited >= WAIT_LIMIT) {
                    func_00186368(D_00200B08, WAIT_LIMIT);
                    return 21;
                }
            }
        } while (status == NOT_READY);
        if (!func_00183528(disc, path)) {
            const char *text = D_00200B68;
            int error = func_00184410();

            switch (error) {
            case -1:
                text = D_00200B78;
                break;
            case 0:
                text = D_00200BA0;
                break;
            case 1:
                text = D_00200BB0;
                break;
            case 19:
                text = D_00200BC8;
                break;
            case 20:
                text = D_00200BE0;
                break;
            case 32:
                text = D_00200C08;
                break;
            case 48:
                text = D_00200C28;
                break;
            case 49:
                text = D_00200C48;
                break;
            case 253:
                text = D_00200C68;
                break;
            }
            func_00186368(D_00200C88, text, path, attempt, ATTEMPT_COUNT);
            attempt++;
            if (attempt < ATTEMPT_COUNT) goto retry;
            func_00138FD8(D_001B7E50->pool, disc, D_00200AD0, 325, 0);
            func_00138FD8(D_001B7E50->pool, file, D_00200AD0, 326, 0);
            return error ? 19 : 23;
        }
        func_00183738(0);
        file->handle.disc = disc;
        file->size = disc->size;
    } else {
        file->handle.descriptor = func_00196038(path, 1);
        if (file->handle.descriptor < 0) {
            func_00138FD8(D_001B7E50->pool, file, D_00200AD0, 351, 0);
            return 23;
        }
        file->size = func_00196440(file->handle.descriptor, 0, 2);
        func_00196440(file->handle.descriptor, 0, 0);
    }
    if (size) *size = file->size;
    *out = file;
    return 0;
}
