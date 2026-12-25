/* SetKeyLocal__24ApeAnimChannelQuaternionPf -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the four components of the current key from an array of floats.
 */

typedef struct ApeAnimChannelQuaternion {
    char pad_00[0x30];
    float x, y, z, w;    /* 0x30: current key */
} ApeAnimChannelQuaternion;

void SetKeyLocal__24ApeAnimChannelQuaternionPf(ApeAnimChannelQuaternion *self, const float *key)
{
    self->x = *key++;
    self->y = *key++;
    self->z = *key++;
    self->w = *key;
}
