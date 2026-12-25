/* GetFromResourceID__8ApeWorldUc -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the world registered under a resource number, or null for the
 * number 0.
 */

typedef struct ApeWorld ApeWorld;

typedef struct ApeWorldGlobals {
    ApeWorld *worlds[8];        /* 0x00 */
} ApeWorldGlobals;

extern ApeWorldGlobals _8ApeWorld$s_Globals;

ApeWorld *GetFromResourceID__8ApeWorldUc(unsigned char id)
{
    int slot = id;

    if (slot != 0) {
        slot--;
        return _8ApeWorld$s_Globals.worlds[slot];
    }
    return 0;
}
