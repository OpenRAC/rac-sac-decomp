/* GRINDRAIL_GrindLockUpdate__Fv -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the player is locked to a rail, holds the camera at the rail's own settings
 * until the player starts to grind.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct GrindRailState {
    void *hudTriggers;            /* 0x00 */
    unsigned char cameraLocked;   /* 0x04 */
    unsigned char cameraReleased; /* 0x05 */
    char pad_06[2];
    VEC3 cameraFacing;            /* 0x08 */
    float cameraDistance;         /* 0x14 */
    float cameraHeight;           /* 0x18 */
    float cameraElevation;        /* 0x1C */
} GrindRailState;

typedef struct RATCHET {
    char pad_000[0xAB4];
    short state; /* 0xAB4 */
} RATCHET;

extern unsigned char g_grindrail_inGrindlock;
extern GrindRailState g_grindrail;
extern RATCHET *g_pRatchetPlayer;
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const VEC3 *facing, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);

void GRINDRAIL_GrindLockUpdate__Fv(void)
{
    if (g_grindrail_inGrindlock && g_grindrail.cameraLocked) {
        if (g_pRatchetPlayer->state == 0x30) {
            g_grindrail.cameraReleased = 1;
        }
        if (!g_grindrail.cameraReleased) {
            CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&g_grindrail.cameraFacing, 0, 1.0f, 2);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(g_grindrail.cameraDistance, 0, 1.0f, 1);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(g_grindrail.cameraHeight, 0, 1.0f, 1);
            CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(g_grindrail.cameraElevation, 0, 1.0f, 1);
        }
        CAMDRIVER_EnableControl__Fb(0);
    }
}
