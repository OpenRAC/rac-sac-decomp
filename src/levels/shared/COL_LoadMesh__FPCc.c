/* COL_LoadMesh__FPCc -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a collision mesh file into a new block of memory and prepares the mesh in
 * it. Returns 0 when the file cannot be opened.
 */

extern unsigned int HIT_size__FPCc(const char *name);
extern void *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *dst, unsigned int size, unsigned int count, int *file);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *COL_LoadMesh__FPUc(unsigned char *data);
extern const char D_L01_002BA850[];

/* An empty request gets no memory. */
static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

void *COL_LoadMesh__FPCc(const char *name)
{
    unsigned int size = HIT_size__FPCc(name);
    int *file = HIT_fopen_easy__FPCcT0(name, D_L01_002BA850);
    unsigned char *data;

    if (file == 0) {
        return 0;
    }
    data = Allocate(size);
    HIT_fread__FPvUiUiPi(data, 1, size, file);
    return COL_LoadMesh__FPUc(data);
}
