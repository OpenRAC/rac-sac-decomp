/* FountainPen_PostAnimCallback__FP4Moby -- 508 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the pen once it has reloaded and, when the trigger was pulled, shoots ink
 * at the target or straight ahead, uses up one shot and warns about low ammo.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct PLAYER;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0x12];
    void *state;                        /* 0x58 */
    char pad_5C[0x14];
    float reload;                       /* 0x70 */
} Moby;

typedef struct FountainPenState {
    struct PLAYER *player;              /* 0x00 */
    char reticle[0x28];                 /* 0x04 */
    unsigned char fire;                 /* 0x2C */
} FountainPenState;

typedef struct PlayerFlags {
    unsigned int word[4];
} PlayerFlags;

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;                  /* 0x60 */
} GadgetData;

typedef struct GadgetDef {
    char pad_00[0x40];
    unsigned int maxAmmo;               /* 0x40 */
} GadgetDef;

extern const SOUND_ASSET_HANDLE D_L01_003ACE58;     /* shot sound */

extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(struct PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern Moby *FountainPen_UpdateTarget__FP4Moby(Moby *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(struct PLAYER *player);
extern void FountainPenInk_Spawn__FP4MobyPC4VEC3(Moby *target, const VEC3 *pos);
extern void FountainPenInk_Spawn__FPC4VEC3T0(const VEC3 *dir, const VEC3 *pos);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);

#define GADGET_FOUNTAIN_PEN 17
#define SHOW_HELP(text, id) \
    do { HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); } while (0)

void FountainPen_PostAnimCallback__FP4Moby(Moby *self)
{
    FountainPenState *state = self->state;
    PlayerFlags flags = PLAYER_GetFlags__FP6PLAYER(state->player);
    GadgetData *data = GADGET_GetData__FUi(GADGET_FOUNTAIN_PEN);

    if (self->reload <= 0.0f && (flags.word[0] & 0x20) && data->ammo != 0) {
        Moby *target = FountainPen_UpdateTarget__FP4Moby(self);

        if (state->fire) {
            VEC3 pos;

            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACE58, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            state->fire = 0;
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 3, 1, 0);
            if (target != 0) {
                FountainPenInk_Spawn__FP4MobyPC4VEC3(target, &pos);
            } else {
                FountainPenInk_Spawn__FPC4VEC3T0(
                    (const VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(state->player)->row[2], &pos);
            }
            self->mode = 15;
            data->ammo--;
            if ((float)data->ammo < (float)GADGET_GetDataDef__FUi(GADGET_FOUNTAIN_PEN)->maxAmmo * 0.5f) {
                SHOW_HELP("ht_blackout_pen_ammo", -131);
            }
            self->reload = 25.0f;
        }
    }
}
