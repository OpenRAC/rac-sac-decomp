/* Arena4_StartEntryCam__FP7MATRIX4fb -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds the camera at a given matrix for a while as the player enters the arena,
 * puts the player on the floor behind it and takes the controls away.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned int D_L21_0028D18C;
extern unsigned char D_L21_0028D18B;
extern int D_L21_003D2878;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id,
    void *fn, void *arg);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ void SetPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void AddScaled(VEC4 *v, const VEC4 *d, float s)
{
    v->x += d->x * s;
    v->y += d->y * s;
    v->z += d->z * s;
}

void Arena4_StartEntryCam__FP7MATRIX4fb(MATRIX4 *camera, float time, int shake)
{
    VEC4 pos;

    if ((unsigned char)FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
        FIRSTPERSON_ExitState__FP6PLAYERb(g_pActivePlayer, 0);
    }
    D_L21_0028D18C = (unsigned int)time;
    D_L21_0028D18B = shake;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, camera);
    SetPoint(&pos, &camera->pos);
    GU_ClampToFloor__FP4VEC3fPfb(&pos, 7.0f, 0, 1);
    AddScaled(&pos, &camera->up, -0.5f);
    PLAYER_SetPosition__FPC4VEC3(&pos);
    CONTROLLER_SetActiveContext__FUi(0x1000);
    if (shake) {
        D_L21_003D2878 = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x71D3F266,
            &camera->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
}
