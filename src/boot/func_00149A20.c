/* func_00149A20 -- 524 bytes.
 *
 * Reads from an open file, either from the disc or through the host file
 * calls. The size should be a whole number of sectors; a message is printed
 * when it is not. For the disc, waits up to two seconds for the drive, starts
 * the read of the sectors and waits up to two seconds for its end; when that
 * time runs out it prints a message and gives no bytes. If the read cannot be
 * started it gives up the lock of the sound system for a short pause and tries
 * again, except in two threads that must not wait, where it returns 21. Moves
 * the position on and stores the number of bytes when asked. Returns 37 without
 * a file, otherwise 0. The retail code also sets the number of bytes to 0 again
 * after each failed start and when the time for the read runs out, and before it
 * gives up the lock it tests again for the thread that started the sound output,
 * for which it has already returned.
 */

typedef struct DiscFile {
    unsigned int sector;                /* 0x0 */
} DiscFile;

typedef struct File {
    union {
        DiscFile *disc;
        int descriptor;
    } file;                             /* 0x0 */
    unsigned int position;              /* 0x4 */
    int onDisc;                         /* 0x8 */
} File;

typedef struct ReadMode {
    unsigned char tries;
    unsigned char spindle;
    unsigned char pattern;
    unsigned char pad;
} ReadMode;

extern int D_001B7E58;                  /* a thread that must not wait */
extern int D_001B8108;                  /* the other one, which started the sound output */
extern const char D_00200CC8[];
extern const char D_00200D08[];
extern const char D_00200D68[];
extern const char D_00200DE0[];
extern int func_00149E38(unsigned int milliseconds);
extern int func_00149F08(int *thread);
extern int func_00168DA0(int start);
extern int func_00183738(int mode);
extern int func_00184170(unsigned int sector, unsigned int count, void *buffer, ReadMode *mode);
extern int func_00186368(const char *format, ...);
extern int func_00196680(int descriptor, void *buffer, int size);

int func_00149A20(File *self, void *buffer, unsigned int size, unsigned int *read)
{
    unsigned int bytes;

    if (!self) return 37;
    bytes = 0;
    if (size & 0x7FF) func_00186368(D_00200CC8);

    if (self->onDisc) {
        int thread;
        int waited;
        ReadMode mode;

        func_00149F08(&thread);
        while (1) {
            DiscFile *file = self->file.disc;
            unsigned int sectors = size >> 11;

            waited = 0;
            while (func_00183738(1)) {
                func_00149E38(5);
                waited += 5;
                if (waited >= 2000) break;
            }
            mode.tries = 0;
            mode.spindle = 0;
            mode.pattern = 0;
            if (func_00184170(file->sector + (self->position >> 11), sectors, buffer, &mode)) {
                waited = 0;
                while (func_00183738(1)) {
                    func_00149E38(5);
                    waited += 5;
                    if (waited >= 2000) {
                        func_00186368(D_00200D08, 2000);
                        bytes = 0;
                        break;
                    }
                }
                if (waited < 2000) {
                    bytes = sectors;
                    bytes *= 2048;
                }
                break;
            }
            bytes = 0;
            if (thread == D_001B8108 || thread == D_001B7E58) return 21;
            if (thread != D_001B8108) func_00168DA0(0);
            func_00149E38(5);
            if (thread != D_001B8108) func_00168DA0(1);
        }
    } else {
        bytes = func_00196680(self->file.descriptor, buffer, size);
        if (bytes > size) {
            func_00186368(D_00200D68, bytes, size);
            bytes = size;
            func_00186368(D_00200DE0);
        }
    }
    if (bytes) self->position += bytes;
    if (read) *read = bytes;
    return 0;
}
