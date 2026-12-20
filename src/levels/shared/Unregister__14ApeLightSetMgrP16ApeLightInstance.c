/* Unregister__14ApeLightSetMgrP16ApeLightInstance -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a light instance from every light set the manager holds.
 */

struct ApeLightSet;
struct ApeLightInstance;

extern struct ApeLightSet *GetFromIdx__14ApeLightSetMgrUc(unsigned char idx);
extern void Remove__11ApeLightSetP16ApeLightInstance(struct ApeLightSet *self, struct ApeLightInstance *light);

void Unregister__14ApeLightSetMgrP16ApeLightInstance(struct ApeLightInstance *light)
{
    struct ApeLightSet *set;
    int i;

    for (i = 0; (set = GetFromIdx__14ApeLightSetMgrUc(i)) != 0; i++)
        Remove__11ApeLightSetP16ApeLightInstance(set, light);
}
