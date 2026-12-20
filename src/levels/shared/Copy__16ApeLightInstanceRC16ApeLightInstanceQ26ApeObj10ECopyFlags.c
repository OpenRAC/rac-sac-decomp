/* Copy__16ApeLightInstanceRC16ApeLightInstanceQ26ApeObj10ECopyFlags -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the base instance state, then the light instance's own byte at 0x150.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_19CE88.c (shape only).
 */

struct ApeLightInstance {
    unsigned char pad00[0x150];
    unsigned char field150;     /* 0x150 */
};

extern void Copy__11ApeInstanceRC11ApeInstanceQ26ApeObj10ECopyFlags(void *self, const void *other, int flags);

void Copy__16ApeLightInstanceRC16ApeLightInstanceQ26ApeObj10ECopyFlags(struct ApeLightInstance *self, const struct ApeLightInstance *other, int flags)
{
    Copy__11ApeInstanceRC11ApeInstanceQ26ApeObj10ECopyFlags(self, other, flags);
    self->field150 = other->field150;
}
