/* InitialCamera_Init__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On the first init of a level, applies the camera configuration of the
 * moby unless it is disabled or the next level was already seen; returns
 * whether the camera was set up.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17CD58.c.
 */

typedef struct InitialCamCfg {
    float f[5];             /* 0x00 */
    unsigned char on;       /* 0x14 */
} InitialCamCfg;

typedef struct Moby {
    char pad_00[0x30];
    float pos_30[3];        /* 0x30 */
    char pad_3C[0x54 - 0x3C];
    InitialCamCfg *cfg_54;  /* 0x54 */
} Moby;

extern unsigned char g_moby_firstInit;
extern int G_levelId;
extern int GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int level);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(float *pos, int b, float f, void *geom);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void PLAYER_SetUserCam__Fb(int on);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);

int InitialCamera_Init__FP4Moby(Moby *self)
{
    InitialCamCfg *cfg;

    cfg = self->cfg_54;
    if (g_moby_firstInit != 0) {
        if (cfg->on == 0 || GLOBALVARS_HasLevelBeenSeen__FUi(G_levelId + 1) == 0) {
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(self->pos_30, 1, 0.0f, 0);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(cfg->f[0], 200, 1.0f, 3);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(cfg->f[1], 200, 1.0f, 3);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(cfg->f[2], 200, 1.0f, 3);
            CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(cfg->f[3], 200, 1.0f, 3);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(cfg->f[4], 200, 1.0f, 3);
            PLAYER_SetUserCam__Fb(1);
            CAMDRIVER_SetCollision__FbN20(0, 1, 1);
            return 1;
        }
    }
    return 0;
}
