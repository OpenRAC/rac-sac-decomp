/* LoadHdrIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv -- 1252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of a material in any of its three versions, then the
 * shader parameters that fill the rest of the chunk, and hands the result to
 * the material being loaded.
 * Adapted from rac-sac-decomp src/levels/shared/LoadHdrIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv.c.
 */

typedef unsigned int u32;
typedef struct CReader CReader;
typedef struct AglMaterial AglMaterial;

typedef struct RGBA {
    unsigned char r, g, b, a;
} RGBA;

typedef struct MaterialHeader {
    u32 diffuseHash;
    u32 envMapHash;
    u32 normalMapHash;
    u32 specularMapHash;
    u32 decalMapHash;
    u32 nameHash;
    char name[31];              /* 0x18 */
    char pad_37[1];
    unsigned char blendMode;
    unsigned char cullMode;
    unsigned char flags;
    RGBA diffuseColor;
    RGBA specColor;
    float specPower;
    unsigned char clampModeU;
    unsigned char clampModeV;
    unsigned char sortLayer;
    unsigned char envMapType;
    unsigned char envMapBlendMode;
    u32 shaderTypeHash;
    unsigned char paramCount;
    u32 params[16];
} MaterialHeader;

extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *reader, char (*value)[31], const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(CReader *reader, RGBA *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern u32 GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *reader);
extern AglMaterial *ApeBaseObjCast__H1Z11AglMaterial_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__15AglMaterialBaseRQ33IFF8Material6Header(AglMaterial *self, const MaterialHeader *header);
extern const char D_FE_00128268[];
extern const char D_FE_001282A0[];
extern const char D_FE_00128808[];
extern const char D_FE_00128818[];
extern const char D_FE_00128828[];
extern const char D_FE_00128838[];
extern const char D_FE_00128848[];
extern const char D_FE_00128858[];
extern const char D_FE_00128868[];
extern const char D_FE_00128878[];
extern const char D_FE_00128888[];
extern const char D_FE_00128890[];
extern const char D_FE_001288A0[];
extern const char D_FE_001288B0[];
extern const char D_FE_001288C0[];
extern const char D_FE_001288D0[];
extern const char D_FE_001288E0[];
extern const char D_FE_001288F0[];
extern const char D_FE_00128900[];
extern const char D_FE_00128910[];

int LoadHdrIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    MaterialHeader header;
    unsigned char version;
    u32 i;

    memset(&header, 0, sizeof(MaterialHeader));
    version = 4;
    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00128808);
    if (version == 4) {
        Read__Q23IFF7CReaderRUiPCc(reader, &header.diffuseHash, D_FE_00128818);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.envMapHash, D_FE_00128828);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.normalMapHash, D_FE_00128838);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.specularMapHash, D_FE_00128848);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.decalMapHash, D_FE_00128858);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_00128268);
        Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_001282A0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.blendMode, D_FE_00128868);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.cullMode, D_FE_00128878);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.flags, D_FE_00128888);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &header.diffuseColor, D_FE_00128890);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &header.specColor, D_FE_001288A0);
        Read__Q23IFF7CReaderRfPCc(reader, &header.specPower, D_FE_001288B0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.clampModeU, D_FE_001288C0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.clampModeV, D_FE_001288D0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.sortLayer, D_FE_001288E0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.envMapType, D_FE_001288F0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.envMapBlendMode, D_FE_00128900);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.shaderTypeHash, D_FE_00128910);
    } else if (version == 3) {
        Read__Q23IFF7CReaderRUiPCc(reader, &header.diffuseHash, D_FE_00128818);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.envMapHash, D_FE_00128828);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.normalMapHash, D_FE_00128838);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.specularMapHash, D_FE_00128848);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.decalMapHash, D_FE_00128858);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_00128268);
        Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_001282A0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.blendMode, D_FE_00128868);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.cullMode, D_FE_00128878);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.flags, D_FE_00128888);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &header.diffuseColor, D_FE_00128890);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &header.specColor, D_FE_001288A0);
        Read__Q23IFF7CReaderRfPCc(reader, &header.specPower, D_FE_001288B0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.clampModeU, D_FE_001288C0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.clampModeV, D_FE_001288D0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.envMapType, D_FE_001288F0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.envMapBlendMode, D_FE_00128900);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.shaderTypeHash, D_FE_00128910);
    } else if (version == 2) {
        Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_00128268);
        Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_001282A0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.blendMode, D_FE_00128868);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.cullMode, D_FE_00128878);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.flags, D_FE_00128888);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &header.diffuseColor, D_FE_00128890);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &header.specColor, D_FE_001288A0);
        Read__Q23IFF7CReaderRfPCc(reader, &header.specPower, D_FE_001288B0);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.diffuseHash, D_FE_00128818);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.clampModeU, D_FE_001288C0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.clampModeV, D_FE_001288D0);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.envMapHash, D_FE_00128828);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.envMapType, D_FE_001288F0);
        Read__Q23IFF7CReaderRUcPCc(reader, &header.envMapBlendMode, D_FE_00128900);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.normalMapHash, D_FE_00128838);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.specularMapHash, D_FE_00128848);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.decalMapHash, D_FE_00128858);
    }
    header.paramCount = GetBytesLeftInChunk__CQ23IFF7CReader(reader) / sizeof(u32);
    for (i = 0; i < header.paramCount; i++) {
        Read__Q23IFF7CReaderRUiPCc(reader, &header.params[i], 0);
    }
    Serialize__15AglMaterialBaseRQ33IFF8Material6Header(ApeBaseObjCast__H1Z11AglMaterial_Pv15ApeEBaseObjType_PX01(parent, 4), &header);
    return 1;
}
