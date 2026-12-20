/* HIT_size__FPCc -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a named file through the HIT file layer and returns its length by
 * seeking to the current position and reading the offset. The file is closed
 * again; a file that cannot be opened reports a size of zero.
 */

extern void *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern void HIT_fseek__FPii9SEEKPARAM(void *file, int offset, int whence);
extern void HIT_fclose__FPi(void *file);
extern long ftell(void *file);
extern const char D_FE_00124CA0[];
int HIT_size__FPCc(const char *name)
{
    void *file;
    int size;

    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124CA0);
    if (file == 0) {
        return 0;
    }
    HIT_fseek__FPii9SEEKPARAM(file, 0, 1);
    size = ftell(file);
    HIT_fclose__FPi(file);
    return size;
}
