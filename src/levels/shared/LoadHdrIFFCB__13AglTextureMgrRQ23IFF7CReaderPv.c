/* LoadHdrIFFCB__13AglTextureMgrRQ23IFF7CReaderPv -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the texture header: reads the header fields into a local
 * record, then passes it to the texture.
 */

typedef struct CReader CReader;

typedef struct TextureHeader {
    unsigned int nameHash;                  /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
    unsigned char depth;                    /* 0x08 */
    unsigned char bpp;                      /* 0x09 */
    unsigned char type;                     /* 0x0A */
    char name[31];                          /* 0x0B */
} TextureHeader;

extern const char D_FE_00128268[];        /* "nameHash" */
extern const char D_FE_00128278[];        /* "width" */
extern const char D_FE_00128280[];        /* "height" */
extern const char D_FE_00128288[];        /* "depth" */
extern const char D_FE_00128290[];        /* "bpp" */
extern const char D_FE_00128298[];        /* "type" */
extern const char D_FE_001282A0[];        /* "name" */
extern void *memset(void *dst, int value, unsigned int size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *self, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUsPCc(CReader *self, unsigned short *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *self, unsigned int *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *self, char (*value)[31], const char *name);
extern struct AglTexture *ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__14AglTextureBaseRQ33IFF7Texture6Header(struct AglTexture *self, TextureHeader *header);

int LoadHdrIFFCB__13AglTextureMgrRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    TextureHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_00128268);
    Read__Q23IFF7CReaderRUsPCc(reader, &header.width, D_FE_00128278);
    Read__Q23IFF7CReaderRUsPCc(reader, &header.height, D_FE_00128280);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.depth, D_FE_00128288);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.bpp, D_FE_00128290);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.type, D_FE_00128298);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_001282A0);
    Serialize__14AglTextureBaseRQ33IFF7Texture6Header(ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(object, 1), &header);
    return 1;
}
