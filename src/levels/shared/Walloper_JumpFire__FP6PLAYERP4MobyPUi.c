/* Walloper_JumpFire__FP6PLAYERP4MobyPUi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fire button during a jump: starts the ground slam when it is allowed, or else
 * charges the glove with a flash and a sound.
 */

typedef struct PLAYER PLAYER;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int id;
} SOUND_ASSET_HANDLE;

typedef struct GadgetData {
    char pad_00[0x60];
    int slamEnabled;            /* 0x60 */
} GadgetData;

typedef struct WalloperContent {
    char pad_00[0x24];
    float charge;               /* 0x24 */
    char pad_28[0x0C];
    VEC3 handPos;               /* 0x34 */
} WalloperContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    WalloperContent *content;   /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern SOUND_ASSET_HANDLE D_L03_003DACF0;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);

int Walloper_JumpFire__FP6PLAYERP4MobyPUi(PLAYER *player, Moby *self, unsigned int *state)
{
    GadgetData *data = GADGET_GetData__FUi(6);

    if (GADGET_IsModInstalled__FUiUi(6, 14)) {
        WalloperContent *content;

        if (data->slamEnabled != 0) {
            *state = 0x44;
            return 1;
        }
        content = self->content;
        content->charge = 1.0f;
        self->mode = 1;
        self->timer = 30.0f;
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(43, &content->handPos);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DACF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return 0;
}
