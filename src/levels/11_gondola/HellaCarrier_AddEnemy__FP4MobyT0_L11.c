/* HellaCarrier_AddEnemy__FP4MobyT0 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends an enemy pointer to the carrier's fixed-size list when it has
 * room (12 entries), returning 1 on success and 0 when the list is full.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_08BDA0.c.
 */

struct HellaCarrierMoby;

struct HellaCarrierData {
    unsigned char pad_00[0x18];
    void *entries[12];          /* 0x18 */
    int count;                  /* 0x48 */
};

struct HellaCarrierMoby {
    unsigned char pad_00[0x58];
    struct HellaCarrierData *data;      /* 0x58 */
};

int HellaCarrier_AddEnemy__FP4MobyT0(struct HellaCarrierMoby *self, void *enemy)
{
    struct HellaCarrierData *data;
    int count;

    data = self->data;
    count = data->count;
    if (count == 12)
        return 0;
    data->entries[count] = enemy;
    data->count = count + 1;
    return 1;
}
