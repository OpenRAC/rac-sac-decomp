/* GetKey__24ApeAnimChannelQuaternionPf -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the four components of the current key to an array of floats.
 */

typedef struct ApeAnimChannelQuaternion {
    char pad_00[0x30];
    float x, y, z, w;    /* 0x30: current key */
} ApeAnimChannelQuaternion;

void GetKey__24ApeAnimChannelQuaternionPf(const ApeAnimChannelQuaternion *self, float *key)
{
    *key++ = self->x;
    *key++ = self->y;
    *key++ = self->z;
    *key = self->w;
}
