/* StripAllDegenerates__18AglPs2BuildMeshInf -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Joins the strips of a mesh: a repeated index that only started a new strip is taken
 * out, and the top bit of the index that stays marks the restart. Works in memory of the
 * temporary allocator. The retail code also stops in the debugger when it gets here with
 * a triangle strip.
 */

typedef struct AglPs2BuildMeshInf {
    char pad_00[0xC];
    unsigned short *indices;        /* 0x0C */
    char pad_10[0x24];
    unsigned int numIndices;        /* 0x34 */
    char pad_38[0x18];
    int primType;                   /* 0x50 */
} AglPs2BuildMeshInf;

extern void *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(void *self, unsigned int size);
extern void Free__11ApeMemStackPv(void *self, void *memory);
extern void *memcpy(void *dst, const void *src, unsigned int size);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

void StripAllDegenerates__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self)
{
    unsigned short *indices;
    unsigned short *stripped;
    unsigned short *src;
    unsigned short *end;
    unsigned short *dst;
    unsigned int count;

    if (self->primType != 4) {
        return;
    }
    EeBreak();
    stripped = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), self->numIndices * 2);
    indices = self->indices;
    src = indices;
    end = indices + self->numIndices;
    dst = stripped;
    do {
        if (src[0] == src[1]) {
            *dst = src[0] | 0x8000;
            src += 2;
        } else {
            *dst = src[0];
            src++;
        }
        dst++;
    } while (src != end);
    count = dst - stripped;
    if (count != self->numIndices) {
        memcpy(indices, stripped, count * 2);
        self->numIndices = count;
    }
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), stripped);
}
