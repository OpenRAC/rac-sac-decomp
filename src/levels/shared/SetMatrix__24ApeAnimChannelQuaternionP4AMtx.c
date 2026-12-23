/* SetMatrix__24ApeAnimChannelQuaternionP4AMtx -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the matrix pointer and the quaternion extracted from that matrix.
 */

typedef struct AQuat {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    float w;                /* 0x0C */
} AQuat;

struct AMtx;

typedef struct ApeAnimChannelQuaternion {
    char pad_00[0x04];
    const struct AMtx *matrix;  /* 0x04 */
    char pad_08[0x28];
    AQuat key;              /* 0x30 */
} ApeAnimChannelQuaternion;

extern AQuat *__5AQuatRC4AMtx(AQuat *self, const struct AMtx *matrix);

static __inline__ void Assign(AQuat *self, const AQuat *other)
{
    self->x = other->x;
    self->y = other->y;
    self->z = other->z;
    self->w = other->w;
}

void SetMatrix__24ApeAnimChannelQuaternionP4AMtx(ApeAnimChannelQuaternion *self, const struct AMtx *matrix)
{
    AQuat rotation;

    self->matrix = matrix;
    __5AQuatRC4AMtx(&rotation, matrix);
    Assign(&self->key, &rotation);
}
