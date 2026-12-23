/* LoadBonePalIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the bone palette of a sub-mesh: a count followed by one byte per bone.
 * Bones that do not fit a byte are taken off the count.
 */

typedef struct CReader CReader;

typedef struct BonePalette {
    unsigned char count;            /* 0x00 */
    unsigned char bones[1];         /* 0x01 */
} BonePalette;

typedef struct AglSubMesh {
    char pad_00[0x40];
    BonePalette *bonePalette;       /* 0x40 */
} AglSubMesh;

extern AglSubMesh *ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const CReader *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int Read__Q23IFF7CReaderRUsPCc(CReader *self, unsigned short *value, const char *name);

int LoadBonePalIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    AglSubMesh *mesh = ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(object, 2);
    unsigned int count = GetChunkSize__CQ23IFF7CReader(reader) / sizeof(unsigned short);
    unsigned int size = count * sizeof(unsigned short) + 2;
    BonePalette *palette = memset(_Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16), 0, size);
    unsigned int i;

    palette->count = count;
    mesh->bonePalette = palette;
    for (i = 0; i < count; i++) {
        unsigned short value;
        unsigned int bone;

        Read__Q23IFF7CReaderRUsPCc(reader, &value, 0);
        bone = value;
        if (bone >= 0x100)
            palette->count--;
        else
            palette->bones[i] = bone;
    }
    return 1;
}
