/* ApeCookedBuffer_LoadBlkIFFCB__FRQ23IFF7CReaderPv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF block loader for the cooked-buffer loader: clears the current loading
 * buffer, reads the current chunk into it and reports success.
 */

struct IFF7CReader;

struct ApeCookedLoading {
    char pad_00[0x8];
    void *buffer;                   /* 0x08 */
};

extern struct ApeCookedLoading *_16ApeCookedBuffers$s_pCurrentLoading;
extern unsigned int GetChunkSize__CQ23IFF7CReader(const struct IFF7CReader *self);
extern unsigned int Read__Q23IFF7CReaderPvUi(struct IFF7CReader *self, void *buffer, unsigned int size);
extern void *memset(void *dst, int value, unsigned int count);

int ApeCookedBuffer_LoadBlkIFFCB__FRQ23IFF7CReaderPv(struct IFF7CReader *reader, void *unused)
{
    struct ApeCookedLoading *loading = _16ApeCookedBuffers$s_pCurrentLoading;
    unsigned int size = GetChunkSize__CQ23IFF7CReader(reader);

    memset(loading->buffer, 0, size);
    Read__Q23IFF7CReaderPvUi(reader, loading->buffer, size);
    return 1;
}
