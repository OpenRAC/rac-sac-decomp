/* FreeResourceID__8ApeWorldUc -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the slot of the world table that belongs to a resource number;
 * the number 0 means no slot.
 */

typedef struct ApeWorld ApeWorld;

typedef struct ApeWorldGlobals {
    ApeWorld *worlds[8];        /* 0x00 */
} ApeWorldGlobals;

extern ApeWorldGlobals _8ApeWorld$s_Globals;

void FreeResourceID__8ApeWorldUc(ApeWorld *self, unsigned char id)
{
    int slot = id;

    if (slot != 0) {
        slot--;
        _8ApeWorld$s_Globals.worlds[slot] = 0;
    }
}
