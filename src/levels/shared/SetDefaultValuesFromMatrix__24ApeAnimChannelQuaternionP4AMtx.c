/* SetDefaultValuesFromMatrix__24ApeAnimChannelQuaternionP4AMtx -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the rotation of a matrix as the default value of the channel.
 */

typedef struct AMtx AMtx;

typedef struct AQuat {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) AQuat;

typedef struct ApeAnimChannelQuaternion {
    char pad_00[0x40];
    AQuat defaultKey;               /* 0x40 */
} ApeAnimChannelQuaternion;

extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *matrix);

static __inline__ void CopyQuat(AQuat *out, const AQuat *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

void SetDefaultValuesFromMatrix__24ApeAnimChannelQuaternionP4AMtx(ApeAnimChannelQuaternion *self, AMtx *matrix)
{
    AQuat rotation;

    __5AQuatRC4AMtx(&rotation, matrix);
    CopyQuat(&self->defaultKey, &rotation);
}
