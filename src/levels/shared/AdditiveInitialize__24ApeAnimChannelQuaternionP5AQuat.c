/* AdditiveInitialize__24ApeAnimChannelQuaternionP5AQuat -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the additive sum at the identity rotation.
 */

typedef struct AQuat {
    float x, y, z, w;
} AQuat;

typedef struct ApeAnimChannelQuaternion ApeAnimChannelQuaternion;

extern const AQuat _10AQuatConst$IDENT;

static __inline__ void CopyQuat(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void AdditiveInitialize__24ApeAnimChannelQuaternionP5AQuat(ApeAnimChannelQuaternion *self, AQuat *accum)
{
    CopyQuat(accum, &_10AQuatConst$IDENT);
}
