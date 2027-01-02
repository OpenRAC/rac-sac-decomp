/* PorkBombGun_Update__FP4Mobyf -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the reload and cooldown timers, loads the next bomb, and fires
 * or plays the empty click when the player pulls the trigger.
 */

typedef struct PLAYER {
    char pad_000[0x94];
    unsigned int buttons;           /* 0x094 */
    char pad_098[0xD0];
    float speed;                    /* 0x168 */
    char pad_16C[0xF8];
    unsigned int abilities;         /* 0x264 */
} PLAYER;

typedef struct Moby Moby;

typedef struct PorkBombGunState {
    PLAYER *player;                 /* 0x00 */
    Moby *bomb;                     /* 0x04 */
    char pad_08[0x2C];
    float cooldown;                 /* 0x34 */
    float reloadTime;               /* 0x38 */
    unsigned char reloaded;         /* 0x3C */
} PorkBombGunState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PorkBombGunState *state;        /* 0x58 */
};

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                       /* 0x60 */
} GadgetData;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

extern GlobalVars *pGV;
extern SoundHandle D_L03_003DA7E0;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern Moby *PorkBomb_Load__FP4Moby(Moby *moby);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void PlaySound(Moby *moby, const SoundHandle *sound)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

void PorkBombGun_Update__FP4Mobyf(Moby *moby, float dt)
{
    PorkBombGunState *state = moby->state;
    GadgetData *data = GADGET_GetData__FUi(8);
    PLAYER *player = state->player;

    if (state->reloadTime > 0.0f) {
        state->reloadTime -= 1.0f / 25.0f;
        if (state->reloadTime <= 0.0f) {
            state->reloadTime = 0.0f;
            state->reloaded = 1;
        }
    }

    if (state->cooldown > 0.0f) {
        state->cooldown -= 1.0f / 25.0f;
        if (state->cooldown < 0.0f) {
            state->cooldown = 0.0f;
        }
    } else if (state->bomb == 0 && data->ammo != 0) {
        state->bomb = PorkBomb_Load__FP4Moby(moby);
    } else if ((player->abilities & 0x20) && moby->mode == 0) {
        if ((player->buttons & 0x40) || (pGV->unk_42 != 0 && (player->buttons & 0x200))) {
            state->cooldown = 2.0f;
            if (data->ammo != 0) {
                float time;

                data->ammo--;
                moby->mode = 8;
                MOBY_SnapMobyAnim__FP4MobyUif(moby, 2, 0.0f);
                time = 0.2f;
                if (player->speed > 0.01f) {
                    time = 0.1f;
                }
                state->reloadTime = time * 2.0f;
            } else {
                PlaySound(moby, &D_L03_003DA7E0);
            }
        }
    }
}
