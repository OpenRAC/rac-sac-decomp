/* FountainPen_Update__FP4Mobyf -- 300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Hides the fountain pen while Clank is disguised. When the fire button is
 * pressed, asks for a shot, or plays the empty sound when no ammo is left.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct PLAYER;
typedef struct Moby Moby;

struct MobyAnim;
typedef struct MobyAnim MobyAnim;

typedef struct PLAYER {
    char pad_00[0x98];
    unsigned int flags;         /* 0x98 */
} PLAYER;

typedef struct PlayerFlags {
    unsigned int pressed;       /* 0x00 */
    unsigned int pad_04[3];
} PlayerFlags;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;    /* 0x42 */
} GlobalVars;

typedef struct PenState {
    PLAYER *player;             /* 0x00 */
    char reticle[0x28];         /* 0x04 */
    unsigned char fired;        /* 0x2C */
} PenState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0xC];
    PenState *state;            /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
    unsigned short drawFlags;   /* 0x74 */
};

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern SOUND_ASSET_HANDLE D_L01_003ACE48;

extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

void FountainPen_Update__FP4Mobyf(Moby *self, float dt)
{
    PenState *state = self->state;
    PLAYER *player = state->player;
    PlayerFlags flags = PLAYER_GetFlags__FP6PLAYER(player);

    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer))
        self->flags |= 0x20;
    else
        self->flags &= ~0x20;
    self->timer -= 1.0f;
    if (self->mode == 0 && (flags.pressed & 0x20)) {
        if ((player->flags & 0x40) || (pGV->field_42 != 0 && (player->flags & 0x200))) {
            if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player) == 0) {
                if (self->timer < 0.0f) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACE48, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    self->timer = 25.0f;
                }
            } else {
                state->fired = 1;
            }
        }
    }
}
