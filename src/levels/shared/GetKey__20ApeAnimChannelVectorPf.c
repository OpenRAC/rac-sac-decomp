/* GetKey__20ApeAnimChannelVectorPf -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the channel's vector key to three floats.
 */

typedef struct ApeAnimChannelVector {
    char pad_00[0x30];
    float x;                /* 0x30 */
    float y;                /* 0x34 */
    float z;                /* 0x38 */
} ApeAnimChannelVector;

void GetKey__20ApeAnimChannelVectorPf(ApeAnimChannelVector *self, float *out)
{
    *out++ = self->x;
    *out++ = self->y;
    *out = self->z;
}
