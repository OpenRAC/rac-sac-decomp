/* DSAMP_WriteFile__FPCcP4VEC3Ui -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a list of sample points to a text file, one "AddSamp:" line per point,
 * through a small buffer. Returns 1 on success and 0 if the file cannot be opened.
 * The buffer is emptied once more after the last write, though nothing reads it
 * again, and the file is tested a second time before closing; the retail code does both.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern const char D_FE_00124BE0[];
extern const char D_FE_00125048[];
extern const char D_FE_00125058[];
extern void *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fwrite__FPvUiUiPi(void *data, unsigned int size, unsigned int count, void *file);
extern int HIT_fclose__FPi(void *file);
extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *s);

int DSAMP_WriteFile__FPCcP4VEC3Ui(const char *name, VEC3 *points, unsigned int count)
{
    char buffer[0x400];
    int ok = 1;
    void *file;
    int length;
    unsigned int i;

    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124BE0);
    if (file == 0) {
        ok = 0;
    } else {
        buffer[0] = 0;
        length = 0;
        for (i = 0; i < count; i++) {
            sprintf(buffer + length, D_FE_00125048, D_FE_00125058, points[i].x, points[i].y, points[i].z);
            length = strlen(buffer);
            if (length > 0x380) {
                HIT_fwrite__FPvUiUiPi(buffer, 1, length, file);
                buffer[0] = 0;
                length = 0;
            }
        }
        if (length != 0) {
            HIT_fwrite__FPvUiUiPi(buffer, 1, length, file);
            buffer[0] = 0;
        }
    }
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return ok;
}
