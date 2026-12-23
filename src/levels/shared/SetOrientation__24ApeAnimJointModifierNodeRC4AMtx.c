/* SetOrientation__24ApeAnimJointModifierNodeRC4AMtx -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the rotation of the joint from a matrix.
 */

typedef struct AMtx AMtx;

typedef struct AQuat {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) AQuat;

typedef struct ApeAnimJointModifierNode {
    char pad_00[0x30];
    AQuat rotation;                 /* 0x30 */
} ApeAnimJointModifierNode;

extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *matrix);

static __inline__ void CopyQuat(AQuat *out, const AQuat *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

void SetOrientation__24ApeAnimJointModifierNodeRC4AMtx(ApeAnimJointModifierNode *self, const AMtx *matrix)
{
    AQuat rotation;

    __5AQuatRC4AMtx(&rotation, matrix);
    CopyQuat(&self->rotation, &rotation);
}
