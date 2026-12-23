/* CFG_ReleaseGroup__FiP8CfgGroup -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the fields of every group. The field tables of repeated groups were
 * allocated, so they are freed too.
 */

typedef struct CfgField CfgField;

typedef struct CfgGroup {
    const char *name;           /* 0x00 */
    CfgField *fields;           /* 0x04 */
    int fieldCount;             /* 0x08 */
    int unk_0C;                 /* 0x0C */
    char pad_10[0x04];          /* 0x10 */
    int unk_14;                 /* 0x14 */
    char pad_18[0x0C];          /* 0x18 */
} CfgGroup;

extern void CFG_ReleaseConfig__FiP8CfgField(int count, CfgField *fields);
extern void CFG_ReleaseConfigAll__FiP8CfgField(int count, CfgField *fields);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

void CFG_ReleaseGroup__FiP8CfgGroup(int count, CfgGroup *groups)
{
    int i;

    for (i = 0; i < count; i++) {
        if (groups[i].fields != 0) {
            if (groups[i].unk_0C == -1) {
                CFG_ReleaseConfig__FiP8CfgField(groups[i].fieldCount, groups[i].fields);
            } else if (groups[i].unk_14 > 0) {
                CFG_ReleaseConfigAll__FiP8CfgField(groups[i].fieldCount, groups[i].fields);
                _Free__6ApeMemPv10ApeMemPool(groups[i].fields, 0);
            } else {
                CFG_ReleaseConfig__FiP8CfgField(groups[i].fieldCount, groups[i].fields);
                _Free__6ApeMemPv10ApeMemPool(groups[i].fields, 0);
            }
        }
    }
}
