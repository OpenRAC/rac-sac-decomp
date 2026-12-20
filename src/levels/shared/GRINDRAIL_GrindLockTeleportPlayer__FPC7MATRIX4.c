/* GRINDRAIL_GrindLockTeleportPlayer__FPC7MATRIX4 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the active player to the given matrix, then starts the grind-lock
 * camera: azimuth, distance, height and elevation are set at full blend
 * strength and the camera block is flagged as active.
 *
 * Adapted from LEVEL_03:0x05A528 (rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_05A528.c).
 */

typedef struct Block {
    char pad00[4];
    unsigned char active;
    char pad05[0x14 - 5];
    float f14;
    float f18;
    float f1C;
} Block;

extern char *g_pActivePlayer;
extern char D_L03_003DDDF8[];

extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(char *player, const void *matrix);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(void *vec, int a1, float f, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float d, int a0, float f, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float h, int a0, float f, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float e, int a0, float f, int blend);

void GRINDRAIL_GrindLockTeleportPlayer__FPC7MATRIX4(const void *matrix)
{
    Block *b;

    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, matrix);
    b = (Block *)D_L03_003DDDF8;
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(b, 0, 1.0f, 3);
    b = (Block *)((char *)b - 8);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(b->f14, 0, 1.0f, 3);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(b->f18, 0, 1.0f, 3);
    CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(b->f1C, 0, 1.0f, 3);
    b->active = 1;
}
