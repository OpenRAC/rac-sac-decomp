/* ElectricFloorSwitch_DefaultCamera__FP4MobyPC4VEC3b -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the camera to its default view of an electric floor switch, facing against the given
 * direction: a close view while it is in use, or a blend back to the wider one.
 */

struct Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern float atan2f(float y, float x);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float time, int blend);

void ElectricFloorSwitch_DefaultCamera__FP4MobyPC4VEC3b(struct Moby *moby, const VEC3 *dir, int close)
{
    if (close) {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.9f, 100, 1.0f, 3);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.9f, 100, 1.0f, 3);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(-0.4f + atan2f(-dir->z, -dir->x), 100, 1.0f, 3);
    } else {
        float azimuth = atan2f(-dir->z, -dir->x);

        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(4.0f, 500, 0.25f, 0);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(azimuth, 500, 0.25f, 0);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.8f, 500, 0.25f, 0);
    }
}
