/* CAMSHAKE_VelocityImpulse__FPC4VEC3 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an impulse to the velocity of the camera shake.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CAMDRIVER_Teleport__FPC4VEC3.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern VEC3 D_L01_0031A65C;

void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *impulse)
{
    D_L01_0031A65C.x += impulse->x;
    D_L01_0031A65C.y += impulse->y;
    D_L01_0031A65C.z += impulse->z;
}
