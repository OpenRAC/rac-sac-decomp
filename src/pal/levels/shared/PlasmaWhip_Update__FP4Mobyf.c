/* PlasmaWhip_Update__FP4Mobyf -- 1236 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the plasma whip held by the player: starts and stops its line and
 * sound with the ammunition, follows the player's swing animations, and fires
 * or plays the empty click when the attack button is used.
 */

typedef struct Moby Moby;
typedef struct GadgetData GadgetData;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x0 */
    unsigned int word_04;           /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct Line_Group {
    char pad_000[0x21C];
} Line_Group;

typedef struct MATRIX4 {
    float m[4][4];
} __attribute__((aligned(16))) MATRIX4;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x54];
    unsigned int buttons;           /* 0x094 */
    char pad_098[0x1C8];
    Moby *moby;                     /* 0x260 */
    unsigned int ability_0 : 1;     /* 0x264 */
    unsigned int canUseGadget : 1;
    unsigned int ability_2 : 3;
    unsigned int canAttack : 1;
    unsigned int ability_6 : 26;
    char pad_268[0x154];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x6F4];
    short stateId;                  /* 0xAB4 */
} PLAYER;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
    unsigned int flag_0 : 3;        /* 0x004 */
    unsigned int swinging : 1;
    unsigned int transformed : 1;
    unsigned int flag_5 : 27;
    Line_Group lines;               /* 0x008 */
    int hitCount;                   /* 0x224 */
    Moby *hits[32];                 /* 0x228 */
    int lastState;                  /* 0x2A8 */
    int lastAnim;                   /* 0x2AC */
    char pad_2B0[0x280];
    float animSpeed;                /* 0x530 */
    Moby *snake;                    /* 0x534 */
    float snakeTime;                /* 0x538 */
    unsigned int sound;             /* 0x53C */
    unsigned char phase;            /* 0x540 */
} WhipState;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    WhipState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

struct GadgetData {
    char pad_00[0x60];
    int ammo;                       /* 0x60 */
};

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;        /* 0x42 */
} GlobalVars;

extern int D_L03_00295EB8[];
extern SOUND_ASSET_HANDLE D_L03_003DA720[];
extern SOUND_ASSET_HANDLE D_L03_003DA730;
extern SOUND_ASSET_HANDLE D_L03_003DA740;
extern SOUND_ASSET_HANDLE D_L03_003DA760;
extern GlobalVars *pGV;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void PlasmaWhip_LineStart__FP10Line_GroupiP4Moby(Line_Group *lines, int type, Moby *moby);
extern void PlasmaWhip_LineStop__FP10Line_Group(Line_Group *lines);
extern void FireSnake_Fade__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol,
                                                                 float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);

void PlasmaWhip_Update__FP4Mobyf(Moby *self, float dt)
{
    WhipState *state;
    PLAYER *player;
    GadgetData *data;
    float time;
    float speed;
    int index;

    state = self->state;
    player = state->player;
    data = GADGET_GetData__FUi(7);

    if (state->phase == 0) {
        PlasmaWhip_LineStart__FP10Line_GroupiP4Moby(&state->lines, D_L03_00295EB8[state->transformed], self);
        state->phase = 1;
    } else if (state->phase == 1) {
        /* the line is running */
    } else if (state->phase == 2) {
        PlasmaWhip_LineStop__FP10Line_Group(&state->lines);
        if (state->snake != 0) {
            FireSnake_Fade__FP4Moby(state->snake);
            state->snake = 0;
        }
        state->phase = 3;
    } else if (state->phase == 3) {
        if (data->ammo != 0) {
            state->phase = 0;
            index = state->transformed ? 2 : 1;
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L03_003DA720[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
    }

    if (!state->transformed && GADGET_IsTransformed__FUi(7)) {
        state->transformed = 1;
        PlasmaWhip_LineStop__FP10Line_Group(&state->lines);
        PlasmaWhip_LineStart__FP10Line_GroupiP4Moby(&state->lines, D_L03_00295EB8[state->transformed], self);
        MOBY_StopSound__FUi(state->sound);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            self, &D_L03_003DA730, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }

    if (player->stateId != state->lastState) {
        state->lastState = player->stateId;
        state->hitCount = 0;
    }

    if (player->anim != state->lastAnim) {
        state->lastAnim = player->anim;
        state->snakeTime = -1.0f;
        time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);
        speed = player->moby->anim->speed;
        switch (player->anim) {
        case 0x6A:
            MOBY_SnapMobyAnim__FP4MobyUif(self, 0, time);
            state->swinging = 1;
            state->animSpeed = 1.5f;
            self->anim->speed = speed;
            break;
        case 0x6D:
            MOBY_SnapMobyAnim__FP4MobyUif(self, 3, time);
            state->swinging = 1;
            state->animSpeed = 1.0f;
            self->anim->speed = speed;
            break;
        case 0x6B:
            MOBY_SnapMobyAnim__FP4MobyUif(self, 1, time);
            state->swinging = 1;
            state->animSpeed = 1.5f;
            self->anim->speed = speed;
            if (GADGET_IsTransformed__FUi(7))
                state->snakeTime = 0.166333333f;
            break;
        case 0x6C:
            MOBY_SnapMobyAnim__FP4MobyUif(self, 2, time);
            state->swinging = 1;
            state->animSpeed = 1.5f;
            self->anim->speed = speed;
            if (GADGET_IsTransformed__FUi(7))
                state->snakeTime = 0.366333336f;
            break;
        case 0x6E:
            MOBY_SnapMobyAnim__FP4MobyUif(self, 4, time);
            state->swinging = 1;
            state->animSpeed = 1.0f;
            self->anim->speed = speed;
            break;
        case 0x6F:
            MOBY_SnapMobyAnim__FP4MobyUif(self, 5, time);
            state->swinging = 1;
            state->animSpeed = 1.0f;
            self->anim->speed = speed;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA740, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            break;
        default:
            if (data->ammo == 0 && state->phase == 1) {
                state->phase = 2;
                MOBY_StopSound__FUi(state->sound);
            }
            state->swinging = 0;
            state->animSpeed = 1.0f;
            break;
        }
    }

    if (player->canUseGadget && player->canAttack && self->mode == 0 && player->stateId != 0x47
        && ((player->buttons & 0x40) || (pGV->field_42 != 0 && (player->buttons & 0x200)))) {
        if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player) != 0) {
            self->mode = 0x15;
            data->ammo--;
        } else {
            self->timer -= 1.0f;
            if (self->timer <= 0.0f) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA760, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                self->timer = 6.0f;
            }
        }
    }
}
