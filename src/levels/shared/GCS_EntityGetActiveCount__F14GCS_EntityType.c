/* GCS_EntityGetActiveCount__F14GCS_EntityType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many entities of a type are active, asked of that type's own
 * counting function.
 */

typedef struct GCS_EntityClass {
    char pad_00[0x10];
    int (*getActiveCount)(void);    /* 0x10 */
} GCS_EntityClass;

extern GCS_EntityClass D_L24_0025AB38[9];

int GCS_EntityGetActiveCount__F14GCS_EntityType(int type)
{
    const GCS_EntityClass *entity = &D_L24_0025AB38[type];

    return entity->getActiveCount();
}
