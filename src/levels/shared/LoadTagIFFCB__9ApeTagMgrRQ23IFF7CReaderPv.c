/* LoadTagIFFCB__9ApeTagMgrRQ23IFF7CReaderPv -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback: reads a tag chunk into a freshly allocated buffer,
 * wraps it in a new tag, and stores the tag in the caller's reference slot.
 */

struct ApeTag {
    unsigned short pad_00;       /* +0x00 */
    char pad_02[2];
    unsigned int pad_04;         /* +0x04 */
    unsigned int pad_08;         /* +0x08 */
};

extern unsigned int GetChunkSize__CQ23IFF7CReader(const void *reader);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void SetData__6ApeTagPcUi(struct ApeTag *tag, void *data, unsigned int size);
extern void Read__Q23IFF7CReaderPvUi(void *reader, void *data, unsigned int size);
extern void *__as__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void *ref, struct ApeTag *tag);
extern void Release__6ApeTag(struct ApeTag *tag);

int LoadTagIFFCB__9ApeTagMgrRQ23IFF7CReaderPv(void *reader, void *userdata)
{
    unsigned int size;
    void *data;
    struct ApeTag *tag;

    size = GetChunkSize__CQ23IFF7CReader(reader);
    data = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10);
    tag = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 0x10);
    tag->pad_00 = 1;
    tag->pad_04 = 0;
    tag->pad_08 = 0;
    SetData__6ApeTagPcUi(tag, data, size);
    Read__Q23IFF7CReaderPvUi(reader, data, size);
    __as__t10ApeTRefPtr1Z6ApeTagP6ApeTag((char *)userdata + 8, tag);
    Release__6ApeTag(tag);
    return 1;
}
