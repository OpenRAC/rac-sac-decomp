/* Klunk_SetupCamera__FPC17KlunkCameraConfig -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the camera to the place a Klunk camera setup asks for, relative to the direction the
 * player looks in.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct KlunkCameraConfig {
    float distance;                         /* 0x00 */
    float height;                           /* 0x04 */
    float azimuth;                          /* 0x08 */
    float lookUp;                           /* 0x0C */
} KlunkCameraConfig;

typedef struct PLAYER {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern float atan2f(float y, float x);
extern float floorf(float x);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);

/* Brings an angle into the range from -pi to pi. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

void Klunk_SetupCamera__FPC17KlunkCameraConfig(const KlunkCameraConfig *config)
{
    float time = 1.0f;
    float azimuth = WrapAngle(atan2f(-g_pActivePlayer->forward.z, -g_pActivePlayer->forward.x) + config->azimuth);

    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(config->distance, 10, time, 3);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(config->height, 10, time, 3);
    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(azimuth, 10, time, 3);
    CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(0.0f, 10, time, 3);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(config->lookUp, 10, time, 3);
    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
}
