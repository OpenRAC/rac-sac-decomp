/* ClankHoverBoat_UpdateHydrofoil__FP4Moby -- 752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the hydrofoil jump of the hover boat: both shoulder buttons raise the boat, it
 * stays up while they are held and the time lasts, then it sinks back.
 * The gauge is refreshed by the same call in both branches of the raised state, as
 * in the original.
 */

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int held;                      /* 0x94 */
    unsigned int pressed;                   /* 0x98 */
} PLAYER;

typedef struct HoverBoat {
    char pad_00[0x1E];
    unsigned char onGround;                 /* 0x1E */
    char pad_1F[0xD5];
    int anim;                               /* 0xF4 */
    char pad_F8[0xE8];
    float hydrofoilHeight;                  /* 0x1E0 */
    float hydrofoilSpeed;                   /* 0x1E4 */
    int hydrofoilState;                     /* 0x1E8 */
    int hydrofoilTimer;                     /* 0x1EC */
    unsigned char jumpQueued;               /* 0x1F0 */
} HoverBoat;

typedef struct Moby {
    char pad_00[0x58];
    HoverBoat *state;                       /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

#define BUTTON_L 0x100
#define BUTTON_R 0x200
#define BUTTON_JUMP 0x80

extern PLAYER *g_pActivePlayer;
extern void ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *moby, int anim, float blend);
extern void HUDMOOTATOR_SetCaptionID__FUi(unsigned int id);
extern void HUDMOOTATOR_Refresh__FfUcf(float value, unsigned char slot, float speed);

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

static __inline__ void SpringToZero(float *x, float *vel, float step, float decay)
{
    float d = *x;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n;
    *vel = v - n * step;
}

static __inline__ int IsPlaying(const HoverBoat *boat, int anim)
{
    return boat->anim == anim;
}

void ClankHoverBoat_UpdateHydrofoil__FP4Moby(Moby *moby)
{
    HoverBoat *boat = moby->state;
    PLAYER *player = g_pActivePlayer;

    switch (boat->hydrofoilState) {
    case 0:
        if (boat->onGround && (boat->anim == 1 || boat->anim == 4 || boat->anim == 5)) {
            if (((player->pressed & BUTTON_L) && (player->held & BUTTON_R)) ||
                ((player->pressed & BUTTON_R) && (player->held & BUTTON_L))) {
                HUDMOOTATOR_SetCaptionID__FUi(0x1224);
                boat->hydrofoilState = 1;
                player->pressed &= ~(BUTTON_L | BUTTON_R | BUTTON_JUMP);
                moby->drawFlags &= ~1;
                boat->hydrofoilTimer = 100;
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, 1, 0.1f);
            }
        }
        break;
    case 1:
        SpringTo(&boat->hydrofoilHeight, &boat->hydrofoilSpeed, 0.5f, 18.0f * (1.0f / 25.0f), 0.548811615f);
        boat->hydrofoilTimer--;
        player->pressed &= ~BUTTON_JUMP;
        if (!boat->onGround || boat->hydrofoilTimer <= 0 ||
            (player->held & (BUTTON_L | BUTTON_R)) != (BUTTON_L | BUTTON_R) || !IsPlaying(boat, 1)) {
            HUDMOOTATOR_Refresh__FfUcf(boat->hydrofoilTimer / 100.0f, 2, 0.0001f);
            boat->hydrofoilState = 2;
            boat->hydrofoilTimer = 0;
        } else {
            HUDMOOTATOR_Refresh__FfUcf(boat->hydrofoilTimer / 100.0f, 2, 0.0001f);
        }
        break;
    case 2:
        SpringToZero(&boat->hydrofoilHeight, &boat->hydrofoilSpeed, 18.0f * (1.0f / 25.0f), 0.548811615f);
        if (boat->hydrofoilHeight <= 0.05f) {
            boat->hydrofoilHeight = 0.0f;
            boat->hydrofoilSpeed = 0.0f;
            boat->hydrofoilState = 0;
            moby->drawFlags |= 1;
            if (boat->jumpQueued) {
                player->pressed |= BUTTON_JUMP;
                boat->jumpQueued = 0;
            }
        } else if (player->pressed & BUTTON_JUMP) {
            player->pressed &= ~BUTTON_JUMP;
            boat->jumpQueued = 1;
        }
        break;
    }
}
