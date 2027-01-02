/* SkyController_Update__FP4Mobyf -- 244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the clouds layer of the sky slowly and keeps every layer centred on the
 * camera.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[3]; VEC3 pos; float pw; } MATRIX4;

typedef struct SkyParams {
    int unk_00;
    float angle;                /* 0x04 */
} SkyParams;

typedef struct Moby {
    char pad_00[0x54];
    SkyParams *params;          /* 0x54 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern int LEVEL_GetSkyLayerCount__Fv(void);
extern void LEVEL_SetSkyMatrix__FUiP7MATRIX4(unsigned int layer, MATRIX4 *m);
extern void LEVEL_SetSkyPos__FUiPC4VEC3(unsigned int layer, const VEC3 *pos);

/* The camera's matrix, or null before its first update. */
static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void SkyController_Update__FP4Mobyf(Moby *moby, float dt)
{
    SkyParams *params = moby->params;
    const MATRIX4 *camera;
    MATRIX4 mat;
    int i, count;

    params->angle += 0.016667f * (1.0f / 25.0f);
    VEC_ConstructRotYMat4__FP7MATRIX4f(&mat, params->angle);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &mat, 0.01f, 0.01f, 0.01f);

    camera = GetCameraMatrix();
    if (camera != 0) {
        mat.pos.x = camera->pos.x;
        mat.pos.z = camera->pos.z;
    }

    count = LEVEL_GetSkyLayerCount__Fv();
    for (i = 0; i < count; i++) {
        if (i == 1)
            LEVEL_SetSkyMatrix__FUiP7MATRIX4(i, &mat);
        else
            LEVEL_SetSkyPos__FUiPC4VEC3(i, &mat.pos);
    }
}
