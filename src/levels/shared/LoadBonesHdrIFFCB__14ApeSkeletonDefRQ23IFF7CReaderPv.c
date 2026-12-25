/* LoadBonesHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header of every bone of a skeleton definition and looks the
 * parent up among the bones already read, by the hash of its name. The results
 * of the read calls are dropped.
 */

typedef unsigned int u32;

struct CReader;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct BoneData {
    u32 nameHash;                   /* 0x00 */
    u32 parentNameHash;             /* 0x04 */
    Float3 xBasis;                  /* 0x08 */
    Float3 zBasis;                  /* 0x14 */
    Float3 position;                /* 0x20 */
    char name[32];                  /* 0x2C */
} BoneData;

typedef struct ApeBoneDef {
    char pad_00[0x40];
    u32 nameHash;                   /* 0x40 */
    char pad_44[0x20];
    short parent;                   /* 0x64 */
    char pad_66[0x70 - 0x66];
} ApeBoneDef;

typedef struct ApeSkeletonDef {
    char pad_00[0x4];
    unsigned short boneCount;       /* 0x04 */
    ApeBoneDef *bones;              /* 0x08 */
} ApeSkeletonDef;

extern const char D_FE_001343A0[];  /* "nameHash" */
extern const char D_FE_001343B0[];  /* "parentNameHash" */
extern const char D_FE_001343C0[];  /* "xBasis" */
extern const char D_FE_001343C8[];  /* "zBasis" */
extern const char D_FE_001343D0[];  /* "position" */
extern const char D_FE_00134398[];  /* "name" */
extern void *memset(void *dst, int value, u32 size);
extern int Read__Q23IFF7CReaderRUiPCc(struct CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *reader, Float3 *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *reader, char (*value)[32], const char *name);
extern void Serialize__10ApeBoneDefGQ33IFF7BoneDef8BoneData(ApeBoneDef *self, BoneData data);

int LoadBonesHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv(struct CReader *reader, void *object)
{
    ApeSkeletonDef *def = *(ApeSkeletonDef **)object;
    BoneData data;
    ApeBoneDef *bone;
    unsigned int i;
    unsigned int j;

    memset(&data, 0, sizeof(data));
    bone = def->bones;
    for (i = 0; i < def->boneCount; bone++, i++) {
        Read__Q23IFF7CReaderRUiPCc(reader, &data.nameHash, D_FE_001343A0);
        Read__Q23IFF7CReaderRUiPCc(reader, &data.parentNameHash, D_FE_001343B0);
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &data.xBasis, D_FE_001343C0);
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &data.zBasis, D_FE_001343C8);
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &data.position, D_FE_001343D0);
        Read__Q23IFF7CReaderRA31_cPCc(reader, &data.name, D_FE_00134398);
        Serialize__10ApeBoneDefGQ33IFF7BoneDef8BoneData(bone, data);
        for (j = 0; j < i; j++) {
            if (data.parentNameHash == def->bones[j].nameHash) {
                bone->parent = j;
                break;
            }
        }
    }
    return 1;
}
