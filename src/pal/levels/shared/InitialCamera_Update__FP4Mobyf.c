/* InitialCamera_Update__FP4Mobyf -- 212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Holds the opening camera of a level until a button has been pressed, then
 * releases it towards the player's target and removes itself.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct InitialCameraParams {
    char pad_00[0x15];
    unsigned char skipped;          /* 0x15 */
} InitialCameraParams;

typedef struct Moby {
    char pad_00[0x54];
    InitialCameraParams *params;    /* 0x54 */
    char pad_58[0x18];
    float frames;                   /* 0x70 */
} Moby;

extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int flag, float time, void *instance);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void PLAYER_SetUserCam__Fb(int on);

void InitialCamera_Update__FP4Mobyf(Moby *self, float dt)
{
    InitialCameraParams *params = self->params;

    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
    if (!params->skipped)
        params->skipped = CONTROLLER_GetButtonsPressedWithAnalog__FUi(2) != 0;
    self->frames += 1.0f;
    if (self->frames >= 2.0f && params->skipped) {
        CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(GAMETARGET_GetTargetPos__Fv(), 0, 1.0f / 50.0f, 0);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        PLAYER_SetUserCam__Fb(1);
    }
}
