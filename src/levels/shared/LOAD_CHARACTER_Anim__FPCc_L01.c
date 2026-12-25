/* LOAD_CHARACTER_Anim__FPCc -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads an animation file into new memory, behind an empty asset header, and
 * registers it. Returns 0 for a file that cannot be opened. The result of the
 * read is not used.
 */

typedef struct WAD_FILE_HEADER {
    char pad_00[0xC0];
    unsigned char data[1];          /* 0xC0 */
} WAD_FILE_HEADER;

extern const char D_L01_002BA850[];

extern int HIT_size__FPCc(const char *name);
extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);
extern void *LOAD_CHARACTER_Anim__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *header);

void *LOAD_CHARACTER_Anim__FPCc(const char *name)
{
    WAD_FILE_HEADER *header;
    int size;
    int *file;

    size = HIT_size__FPCc(name);
    file = HIT_fopen_internal__FPCcT0(name, D_L01_002BA850);
    if (file == 0) {
        return 0;
    }
    header = _Alloc__6ApeMemUi10ApeMemPooli(size + 0xC0, 0, 16);
    memset(header, 0, 0xC0);
    HIT_fread__FPvUiUiPi(header->data, 1, size, file);
    return LOAD_CHARACTER_Anim__FP15WAD_FILE_HEADER(header);
}
