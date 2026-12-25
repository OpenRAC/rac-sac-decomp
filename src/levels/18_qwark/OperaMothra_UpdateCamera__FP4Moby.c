/* OperaMothra_UpdateCamera__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the camera watch the mothra as a second target from a fixed height and takes
 * its control away from the player.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern float CAMERA_GetDefaultFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);

void OperaMothra_UpdateCamera__FP4Moby(Moby *self)
{
    CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&self->pos, 0.1f, -CAMERA_GetDefaultFov__Fv(), 1);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(2.0f, 1000, 1.0f, 0);
    CAMDRIVER_EnableControl__Fb(0);
}
