/* AllocResourceID__8ApeWorld -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the world in the first free slot of the world table and returns the
 * slot number counted from one, or 0 when the table is full.
 */

typedef struct ApeWorld ApeWorld;

typedef struct ApeWorldGlobals {
    ApeWorld *worlds[8];        /* 0x00 */
} ApeWorldGlobals;

extern ApeWorldGlobals _8ApeWorld$s_Globals;

unsigned char AllocResourceID__8ApeWorld(ApeWorld *self)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (_8ApeWorld$s_Globals.worlds[i] == 0) {
            _8ApeWorld$s_Globals.worlds[i] = self;
            return i + 1;
        }
    }
    return 0;
}
