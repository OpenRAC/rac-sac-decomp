/* ApeCookedBuffer_LoadBufsIFFCB__FRQ23IFF7CReaderPv -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the table of cooked buffers: the first one gets memory of its own, the
 * next three are parts of it. The number at the head of the chunk is read and
 * not used, the size of the chunk gives the number of entries. The results of the
 * read calls are not used either.
 */

typedef unsigned int u32;

struct IFF7CReader;

typedef struct ApeCookedBuffer {
    u32 size;                               /* 0x00 */
    u32 offset;                             /* 0x04 */
    void *data;                             /* 0x08 */
} ApeCookedBuffer;

typedef struct ApeCookedBuffers {
    ApeCookedBuffer buffers[4];             /* 0x00 */
} ApeCookedBuffers;

extern ApeCookedBuffers *_16ApeCookedBuffers$s_pCurrentLoading;
extern int Read__Q23IFF7CReaderRUiPCc(struct IFF7CReader *self, u32 *value, const char *name);
extern u32 GetBytesLeftInChunk__CQ23IFF7CReader(const struct IFF7CReader *self);
extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(u32 alignment, u32 bytes, int pool, int useReserve);
extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, u32 offset);

int ApeCookedBuffer_LoadBufsIFFCB__FRQ23IFF7CReaderPv(struct IFF7CReader *reader, void *parent)
{
    u32 total;
    u32 index;
    u32 offset;
    u32 size;
    u32 count;
    u32 i;

    Read__Q23IFF7CReaderRUiPCc(reader, &total, 0);
    count = GetBytesLeftInChunk__CQ23IFF7CReader(reader) / (3 * sizeof(u32));
    for (i = 0; i < count; i++) {
        ApeCookedBuffer *buffer;

        Read__Q23IFF7CReaderRUiPCc(reader, &index, 0);
        Read__Q23IFF7CReaderRUiPCc(reader, &offset, 0);
        Read__Q23IFF7CReaderRUiPCc(reader, &size, 0);
        buffer = &_16ApeCookedBuffers$s_pCurrentLoading->buffers[index];
        if (index == 0) {
            buffer->size = size;
            buffer->offset = offset;
            buffer->data = apePs2MemMalloc__FUiUi10ApeMemPoolb(0x80, size, 0, 0);
        }
        if (index >= 1 && index <= 3) {
            ApeCookedBuffer *first = _16ApeCookedBuffers$s_pCurrentLoading->buffers;

            buffer->size = size;
            buffer->offset = offset;
            buffer->data = size != 0 ? ApePtrAdd__H1Zv_PX01Ui_PX01(first->data, offset) : 0;
        }
    }
    return 1;
}
