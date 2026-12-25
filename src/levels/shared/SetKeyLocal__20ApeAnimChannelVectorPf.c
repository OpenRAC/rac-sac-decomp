/* SetKeyLocal__20ApeAnimChannelVectorPf -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the channel's vector key from three floats.
 */

typedef struct ApeAnimChannelVector {
    char pad_00[0x30];
    float x;                /* 0x30 */
    float y;                /* 0x34 */
    float z;                /* 0x38 */
} ApeAnimChannelVector;

void SetKeyLocal__20ApeAnimChannelVectorPf(ApeAnimChannelVector *self, const float *in)
{
    self->x = *in++;
    self->y = *in++;
    self->z = *in;
}
