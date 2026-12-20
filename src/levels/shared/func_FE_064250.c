/* func_FE_064250 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For each of the thirteen asset-list heads stored after the first word of
 * the table, walks the WAD asset chain and clears the word at offset 0x80 of
 * every asset on the chain.
 */

typedef struct WAD_FILE_HEADER WAD_FILE_HEADER;

typedef struct WadAssetHeadTable {
    char pad_00[4];
    WAD_FILE_HEADER *heads[13];    /* 0x04 */
} WadAssetHeadTable;

extern WAD_FILE_HEADER *WAD_NextAssetByType__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *asset);

void func_FE_064250(WadAssetHeadTable *table)
{
    unsigned int i;
    WAD_FILE_HEADER *asset;

    for (i = 0; i < 13; i++) {
        asset = table->heads[i];
        if (asset != 0) {
            do {
                *(int *)((char *)asset + 0x80) = 0;
                asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset);
            } while (asset != 0);
        }
    }
}
