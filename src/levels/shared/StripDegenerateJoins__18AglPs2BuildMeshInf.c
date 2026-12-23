/* StripDegenerateJoins__18AglPs2BuildMeshInf -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the doubled indices that join the parts of a triangle strip; the first two
 * indices after a join get the restart bit instead.
 */

typedef unsigned int u32;
typedef unsigned short u16;

struct ApeMemStack;

typedef struct AglPs2BuildMeshInf {
    char pad_00[0xC];
    u16 *indices;                   /* 0x0C */
    char pad_10[0x24];
    u32 numVerts;                   /* 0x34 */
    char pad_38[0x18];
    int primType;                   /* 0x50 */
} AglPs2BuildMeshInf;

#define PRIM_TRISTRIP 4

extern struct ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(struct ApeMemStack *stack, u32 size);
extern void Free__11ApeMemStackPv(struct ApeMemStack *stack, void *memory);
extern void *memcpy(void *dst, const void *src, u32 size);

void StripDegenerateJoins__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self)
{
    if (self->primType == PRIM_TRISTRIP) {
        u16 *buffer = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), self->numVerts * sizeof(u16));
        u16 *indices = self->indices;
        u16 *in = indices;
        u16 *end = indices + self->numVerts;
        u16 *last = end - 3;
        u16 *out = buffer;
        u16 mark = 0;
        u32 count;

        do {
            if (in < last && in[0] == in[1] && in[2] == in[3]) {
                *out++ = mark | in[0];
                in += 2;
                mark = 0x4000;
                *out++ = in[0] | 0x8000;
                in += 2;
            } else {
                *out++ = mark | in[0];
                in++;
            }
            mark <<= 1;
        } while (in != end);

        count = out - buffer;
        if (count != self->numVerts) {
            memcpy(indices, buffer, count * sizeof(u16));
            self->numVerts = count;
        }
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), buffer);
    }
}
