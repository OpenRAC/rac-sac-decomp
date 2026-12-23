/* Lvl07Gear_CheckForBlossom__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for an opening blossom inside the trigger of the gear. When there is
 * one, the gear becomes tangled: its vines are shown and grow, a sound plays and
 * the gear is remembered as done. Returns whether that happened.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct TangleGrowthConfig {
    char pad_00[0x20];
} TangleGrowthConfig;

typedef struct GearParams {
    void *trigger;              /* 0x00 */
} GearParams;

typedef struct GearState {
    char pad_00[0x69];
    unsigned char tangled;      /* 0x69 */
} GearState;

typedef struct MATRIX4 {
    float m[3][4];
    VEC3 pos;                   /* 0x30 */
    float w;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x44 - 0x40];
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    GearParams *params;         /* 0x54 */
    GearState *state;           /* 0x58 */
    unsigned int door;          /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x74 - 0x68];
    unsigned short drawFlags;   /* 0x74 */
    char pad_76[0x80 - 0x76];
} Moby;

extern Moby *D_L19_00278730;
extern Moby *D_L19_00278734;
extern const TangleGrowthConfig g_pLvl07Gear_tangleEffectConf[];
extern SOUND_ASSET_HANDLE D_L19_003BF078;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char channel, int extra);
extern void TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(MATRIX4 *matrix, const TangleGrowthConfig *config);
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);

int Lvl07Gear_CheckForBlossom__FP4Moby(Moby *self)
{
    GearParams *params = self->params;
    GearState *state = self->state;
    Moby *blossom;

    for (blossom = D_L19_00278730; blossom != D_L19_00278734; blossom++) {
        if (blossom->flags & 1) {
            int anim = MOBY_GetMobyAnim__FPC4Moby(blossom);

            if ((anim == 1 || anim == 2) && params->trigger != 0
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &blossom->matrix.pos)) {
                MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 1);
                self->mode = 1;
                state->tangled = 1;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF078, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(&self->matrix, &g_pLvl07Gear_tangleEffectConf[self->form]);
                GLOBALVARS_SetDoorOpen__FUi(self->door);
                return 1;
            }
        }
    }
    return 0;
}
