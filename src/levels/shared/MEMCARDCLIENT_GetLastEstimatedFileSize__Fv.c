/* MEMCARDCLIENT_GetLastEstimatedFileSize__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the estimated file size of the current client, or 0xFFFFFFFF
 * without one.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1331C0.c.
 */

struct Record {
    char pad[0xD4];
    unsigned int value;
};

extern struct Record *D_FE_00108AC8;

unsigned int MEMCARDCLIENT_GetLastEstimatedFileSize__Fv(void)
{
    struct Record *record;

    record = D_FE_00108AC8;
    if (record == 0)
        return 0xFFFFFFFFu;
    return record->value;
}
