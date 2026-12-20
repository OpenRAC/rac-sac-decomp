/* OnSync__11ApeInstanceb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the sync flag is set, refreshes the PVS for the ape instance and, unless
 * its type field is 7, refreshes its light set.
 */

typedef struct ApeInstance {
    char pad_00[0x2];
    unsigned short field_02;    /* 0x02 */
} ApeInstance;

extern void FindPVS__11ApeInstanceb(ApeInstance *self, int arg);
extern void FindLightSet__11ApeInstanceb(ApeInstance *self, int arg);

void OnSync__11ApeInstanceb(ApeInstance *self, int flag)
{
    if (flag != 0) {
        FindPVS__11ApeInstanceb(self, 0);
        if ((self->field_02 & 0x3F) != 7) {
            FindLightSet__11ApeInstanceb(self, 0);
        }
    }
}
