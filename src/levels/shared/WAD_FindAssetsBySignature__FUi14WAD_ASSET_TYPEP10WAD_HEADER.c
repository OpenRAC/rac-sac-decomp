/* WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a signature and asset type in a WAD bucket chain. A type-0x15
 * entry resolves through its link. If the alias is unmapped, the target's
 * mapped-data fields are copied into it.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/FRONTEND_01EF10.c.
 */

typedef int WAD_ASSET_TYPE;

typedef struct Asset {
    unsigned int signature;         /* 0x00 */
    unsigned char pad04[0x60];      /* 0x04 */
    int type;                       /* 0x64 */
    unsigned int payload_size;      /* 0x68 */
    struct Asset *next;             /* 0x6C */
    unsigned char pad70[8];         /* 0x70 */
    unsigned int field78;           /* 0x78 */
    void *mapped_data;              /* 0x7C */
    unsigned char pad80[4];         /* 0x80 */
    struct Asset *link;             /* 0x84 */
} tAsset;

typedef struct WAD_HEADER {
    unsigned char pad_00[0xC0];     /* 0x00 */
    tAsset *bucket[0x400];          /* 0xC0 */
} WAD_HEADER;

tAsset *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(unsigned int signature, WAD_ASSET_TYPE type, WAD_HEADER *wad)
{
    tAsset *asset;
    tAsset *link;
    int entry_type;

    if (wad == 0) {
        return 0;
    }
    if (signature == 0) {
        return 0;
    }
    for (asset = wad->bucket[(signature & 0x3FF) ^ ((unsigned int)type | ((unsigned int)type << 5))]; asset != 0;
         asset = asset->next) {
        if (asset->signature == signature) {
            entry_type = asset->type;
            if (entry_type == type || entry_type == 0x15) {
                break;
            }
        }
    }
    if (asset == 0) {
        return 0;
    }
    if (entry_type == 0x15) {
        link = asset->link;
        if (link != 0 && asset->mapped_data == 0 && link->mapped_data != 0) {
            asset->mapped_data = link->mapped_data;
            asset->payload_size = link->payload_size;
            if (asset->field78 == 0) {
                asset->field78 = link->field78;
            }
        }
        asset = link;
    }
    return asset;
}
