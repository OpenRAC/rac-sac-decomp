/* ButtonWallMounted_ForceButtonCamera__FP4MobyPC4VEC3 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings the camera behind the given direction, at the distance, angle and
 * height kept by the button.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x14];
    float cameraDistance; /* 0x14 */
    float cameraAzimuth;  /* 0x18 */
    float cameraHeight;   /* 0x1C */
} ButtonState;

typedef struct {
    char pad_00[0x58];
    ButtonState *state; /* 0x58 */
} Moby;

extern float atan2f(float y, float x);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);

void ButtonWallMounted_ForceButtonCamera__FP4MobyPC4VEC3(Moby *self, const VEC3 *direction)
{
    ButtonState *state = self->state;
    float time = 1.0f;
    float azimuth = atan2f(-direction->z, -direction->x) + state->cameraAzimuth;

    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(state->cameraDistance, 100, time, 3);
    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(azimuth, 100, time, 3);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(state->cameraHeight, 100, time, 3);
}
