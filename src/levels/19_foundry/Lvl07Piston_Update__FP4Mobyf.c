/* Lvl07Piston_Update__FP4Mobyf -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a piston: it rises to its working height, then swings up and down while
 * it is starting or stopping, and carries the player standing on it along.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct PistonParams {
    float amplitude;                /* 0x00 */
    char pad_04[8];
    float startPhase;               /* 0x0C */
    float startDepth;               /* 0x10 */
    float maxSpeed;                 /* 0x14 */
} PistonParams;

typedef struct PistonState {
    char pad_00[0x18];
    float speed;                    /* 0x18 */
    float height;                   /* 0x1C */
    int sound;                      /* 0x20 */
} PistonState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PistonParams *params;           /* 0x54 */
    PistonState *state;             /* 0x58 */
    char pad_5C[0x14];
    float phase;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x194];
    float groundHeight;             /* 0x1D4 */
    float floorHeight;              /* 0x1D8 */
    float fallSpeed;                /* 0x1DC */
    char pad_1E0[0x4C];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;             /* 0x264 */
} PLAYER;

extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L19_003BF180;
/* The player in control. */
typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle,
                                                                 float volume, float pitch, int b, float dist,
                                                                 unsigned char c, int d);
extern float sinf(float x);
extern void Lvl07Piston_Moved__FP4Moby(Moby *self);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void Lvl07Piston_Update__FP4Mobyf(Moby *self, float dt)
{
    PistonState *state = self->state;
    PistonParams *params = self->params;

    if (state->sound == G_invalidSoundHandle)
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF180, 1.0f, 1.0f, 1,
                                                                            1.0f, 0, 0);

    switch (self->mode) {
    case 1:
        self->pos.y += 0.1f;
        if (self->pos.y >= state->height) {
            self->pos.y = state->height;
            self->mode = 4;
        }
        break;
    case 2:
    case 4:
    case 5: {
        VEC4 target;
        VEC4 delta;

        if (self->mode == 2) {
            if (state->speed > 0.01f) {
                state->speed -= 0.01f;
                if (state->speed <= 0.01f)
                    state->speed = 0.01f;
            }
        } else if (self->mode == 4) {
            if (state->speed < params->maxSpeed) {
                state->speed += 0.01f;
                if (state->speed >= params->maxSpeed)
                    state->speed = params->maxSpeed;
            }
        }
        self->phase += state->speed;
        if (self->phase >= 1.0f) {
            if (self->mode == 2 && state->speed <= 0.01f) {
                self->phase = 0.0f;
                self->mode = 3;
                self->pos.y = state->height;
                break;
            }
            if (self->mode == 4 && state->speed >= params->maxSpeed) {
                self->phase = 0.0f;
                self->mode = 5;
                self->pos.y = state->height;
                break;
            }
            self->phase -= 1.0f;
        }
        Copy(&target, &self->pos);
        target.y = state->height + sinf(self->phase * 6.2831855f) * params->amplitude;
        Subtract(&delta, &target, &self->pos);
        Add(&self->pos, &self->pos, &delta);
        if ((g_pActivePlayer.player->flags & 2) && g_pActivePlayer.player->ground == self) {
            PLAYER *player = g_pActivePlayer.player;

            player->floorHeight = player->groundHeight = self->pos.y;
            player->pos.y = self->pos.y;
            player->flags |= 0x800000;
            player->fallSpeed = 0.0f;
        }
        Lvl07Piston_Moved__FP4Moby(self);
        break;
    }
    }
}
