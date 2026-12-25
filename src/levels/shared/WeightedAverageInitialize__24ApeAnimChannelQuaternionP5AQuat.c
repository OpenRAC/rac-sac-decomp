/* WeightedAverageInitialize__24ApeAnimChannelQuaternionP5AQuat -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a weighted average of quaternion keys from zero.
 */

typedef struct AQuat {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
    float w;    /* 0xC */
} AQuat;


extern const AQuat _10AQuatConst$ZERO;

static __inline__ void Copy(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void WeightedAverageInitialize__24ApeAnimChannelQuaternionP5AQuat(void *self, AQuat *sum)
{
    Copy(sum, &_10AQuatConst$ZERO);
}
