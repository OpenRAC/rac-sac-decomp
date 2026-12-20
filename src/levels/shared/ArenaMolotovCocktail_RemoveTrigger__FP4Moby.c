/* ArenaMolotovCocktail_RemoveTrigger__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets and releases the trigger held by the molotov cocktail moby, then
 * clears its trigger slot.
 */

struct Moby;

struct MolotovLink {
    void *trigger;                                        /* 0x00 */
};

struct MolotovData {
    unsigned char pad_00[0x48];
    void *trigger;                                        /* 0x48 */
    int triggerId;                                        /* 0x4C */
};

extern void ArenaMolotovManager_ResetTrigger__FP7Trigger(void *trigger);
extern void ArenaMolotovManager_ReleaseTrigger__FP4Mobyi(void *trigger, int id);

void ArenaMolotovCocktail_RemoveTrigger__FP4Moby(struct Moby *moby)
{
    struct MolotovData *data = *(struct MolotovData **)((char *)moby + 0x58);
    struct MolotovLink *link = *(struct MolotovLink **)((char *)moby + 0x54);

    ArenaMolotovManager_ResetTrigger__FP7Trigger(data->trigger);
    ArenaMolotovManager_ReleaseTrigger__FP4Mobyi(link->trigger, data->triggerId);
    data->trigger = 0;
}
