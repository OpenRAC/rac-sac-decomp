/* ReadFile__7ApeFilePCcPUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a whole file into newly allocated memory and returns it, with the size stored
 * through the optional pointer. Returns null when the file or the memory is missing.
 * The results of reading and closing are not checked.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeFile {
    char pad_000[0x110];
    const VMethod *vtable;                  /* 0x110 */
} ApeFile;

extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char D_FE_00130240[];
extern const char D_FE_001302E8[];

static __inline__ int Close(ApeFile *file)
{
    return ((int (*)(void *))file->vtable[2].func)((char *)file + file->vtable[2].delta);
}

static __inline__ int Read(ApeFile *file, void *buffer, unsigned int size, unsigned int *read)
{
    return ((int (*)(void *, void *, unsigned int, unsigned int *))file->vtable[3].func)(
        (char *)file + file->vtable[3].delta, buffer, size, read);
}

static __inline__ unsigned int GetSize(ApeFile *file)
{
    return ((unsigned int (*)(void *))file->vtable[6].func)((char *)file + file->vtable[6].delta);
}

void *ReadFile__7ApeFilePCcPUi(const char *name, unsigned int *size)
{
    ApeFile *file = Open__7ApeFilePCcT1(name, D_FE_00130240);
    unsigned int length;
    void *data;

    if (file == 0) {
        return 0;
    }
    length = GetSize(file);
    data = _Alloc__6ApeMemUi10ApeMemPooli(length, 1, 16);
    if (data == 0) {
        Warn__6ApeLogPCce(D_FE_001302E8, length, name);
        return 0;
    }
    Read(file, data, length, 0);
    if (size != 0) {
        *size = length;
    }
    Close(file);
    return data;
}
