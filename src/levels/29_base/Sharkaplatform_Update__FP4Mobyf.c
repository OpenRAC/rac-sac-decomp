/* Sharkaplatform_Update__FP4Mobyf -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bobs the platform on its spring until the player lands on it; it then shakes
 * for two seconds, sinks with the player, stays down and rises again.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    struct PlatformState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* The platform's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

/* One step of a damped spring, as a 2x2 matrix. */
typedef struct SpringCoef {
    float posFromPos, posFromVel;
    float velFromPos, velFromVel;
} SpringCoef;

typedef struct PlatformState {
    WorldGridTransientLink link;    /* 0x00 */
    float sink;                     /* 0x18 */
    float bobSpeed;                 /* 0x1C */
    float restHeight;               /* 0x20 */
    float bob;                      /* 0x24 */
    SpringCoef idleSpring;          /* 0x28 */
    SpringCoef landSpring;          /* 0x38 */
    int unk_48;                     /* 0x48 */
} PlatformState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x198];
    float floorHeight;              /* 0x1D8 */
    char pad_1DC[0x50];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x24];
    unsigned short groundFlags;     /* 0x254 */
    char pad_256[0xAB6];
    unsigned char snapToFloor;      /* 0xD0C */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int id[2];
} SOUND_ASSET_HANDLE;

extern PlayerRef g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L29_003C4DE8;
extern SOUND_ASSET_HANDLE D_L29_003C4DF0;
extern SOUND_ASSET_HANDLE D_L29_003C4DF8;

extern void Sharkaplatform_Moved__FP4Moby(Moby *moby);
extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void StepSpring(float *pos, float *vel, const SpringCoef *spring)
{
    float newPos = spring->posFromPos * *pos + spring->posFromVel * *vel;
    float newVel = spring->velFromPos * *pos + spring->velFromVel * *vel;

    *pos = newPos;
    *vel = newVel;
}

void Sharkaplatform_Update__FP4Mobyf(Moby *self, float dt)
{
    PlatformState *state = self->state;
    PLAYER *player = g_pActivePlayer.player;

    self->timer -= dt;
    switch (self->mode) {
    case 0:
        StepSpring(&state->bob, &state->bobSpeed, &state->idleSpring);
        self->pos.y = state->restHeight + state->bob;
        Sharkaplatform_Moved__FP4Moby(self);
        if (player->ground == self && CLANK_IsOnGround__FP6PLAYER(player)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4DF8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 1;
            self->timer = 2.0f;
        }
        break;
    case 1:
        StepSpring(&state->bob, &state->bobSpeed, &state->landSpring);
        self->pos.y = state->restHeight + state->bob;
        Sharkaplatform_Moved__FP4Moby(self);
        if (self->timer <= 0.0f) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4DE8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 2;
            self->phase = 0;
        }
        break;
    case 2:
        if (self->phase == 0) {
            PLAYER *rider;

            state->sink -= 0.15f;
            self->pos.y -= 0.15f;
            rider = g_pActivePlayer.player;
            if (CLANK_IsOnGround__FP6PLAYER(rider) && (rider->groundFlags & 8)) {
                rider->pos.y = rider->floorHeight;
                rider->snapToFloor = 1;
            }
            if (state->sink <= -2.25f) {
                self->pos.y += -2.25f - state->sink;
                state->sink = -2.25f;
                self->phase = 1;
                self->timer = 3.0f;
            }
            Sharkaplatform_Moved__FP4Moby(self);
        } else if (self->phase == 1) {
            if (self->timer <= 0.0f) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4DF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                self->phase = 2;
                self->timer = 0.0f;
            }
        } else if (self->phase == 2) {
            state->sink += 0.15f;
            self->pos.y += 0.15f;
            if (state->sink >= 0.0f) {
                self->pos.y -= state->sink;
                state->sink = 0.0f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
                self->mode = 0;
                self->phase = 0;
            }
            Sharkaplatform_Moved__FP4Moby(self);
        }
        break;
    }
}
