/* func_L01_1BEA80 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialization of one translation unit: sets its constant
 * quaternion to the identity.
 */

typedef struct Quat {
    float x, y, z, w;                       /* 0x00 */
} Quat;

extern Quat D_L01_003D99A8;

static __inline__ void InitQuat(Quat *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

void func_L01_1BEA80(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        InitQuat(&D_L01_003D99A8, 0.0f, 0.0f, 0.0f, 1.0f);
    }
}
