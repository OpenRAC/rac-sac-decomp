/* Arena4Drain_Update__FP4Mobyf -- 724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens and closes the shower drain. It closes when the player comes near;
 * while open it collects and drowns enemies, and once closed it starts the
 * punishment and shows a bonus text for the number of enemies drowned. The
 * four cover pieces slide apart by the size of the opening.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Tie;

typedef struct DrainParams {
    Tie *covers[4];             /* 0x00 */
    Moby *unk_10;               /* 0x10 */
} DrainParams;

typedef struct DrainState {
    float opening;              /* 0x00 */
    VEC3 home;                  /* 0x04 */
    Moby *caught[12];           /* 0x10 */
    unsigned int caughtCount;   /* 0x40 */
    unsigned int killCount;     /* 0x44 */
} DrainState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    DrainParams *params;        /* 0x54 */
    DrainState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

enum {
    DRAIN_OPENING,
    DRAIN_OPEN,
    DRAIN_CLOSING,
    DRAIN_CLOSED
};

#define SLIDE_SPEED     (12.0f * (1.0f / 50.0f))
#define OPEN_DISTANCE   1.75f

extern PLAYER *g_pActivePlayer;
extern void Arena4Drain_CollectEnemies__FP4Moby(Moby *self);
extern void Arena4Drain_DrownMobys__FP4Moby(Moby *self);
extern void Arena4_StartPunishMent__FUi(unsigned int kills);
extern void Arena4_DisplayText__FP4VEC3if(VEC3 *pos, int text, float scale);

static __inline__ void CopyVec(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 d;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

void Arena4Drain_Update__FP4Mobyf(Moby *self, float dt)
{
    DrainParams *params = self->params;
    DrainState *state = self->state;
    int i;

    if (DistanceSquared(&g_pActivePlayer->pos, &self->pos) < 25.0f)
        self->mode = DRAIN_CLOSING;

    switch (self->mode) {
    case DRAIN_OPENING:
        state->opening += SLIDE_SPEED;
        if (state->opening > OPEN_DISTANCE) {
            state->opening = OPEN_DISTANCE;
            self->mode = DRAIN_OPEN;
        }
        break;
    case DRAIN_CLOSING:
        if (state->caughtCount != 0) {
            Arena4Drain_DrownMobys__FP4Moby(self);
        } else {
            state->opening -= SLIDE_SPEED;
            if (state->opening < 0.0f) {
                state->opening = 0.0f;
                self->mode = DRAIN_CLOSED;
                Arena4_StartPunishMent__FUi(state->killCount);
                switch (state->killCount) {
                case 2:
                case 3:
                    Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA87, 1.0f);
                    break;
                case 4:
                case 5:
                    Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA88, 1.33f);
                    break;
                case 6:
                case 7:
                    Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA89, 1.66f);
                    break;
                case 8:
                case 9:
                    Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA8A, 2.0f);
                    break;
                case 10:
                case 11:
                    Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA8B, 2.5f);
                    break;
                case 12:
                    Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA8C, 3.0f);
                    break;
                }
                state->killCount = 0;
            }
        }
        break;
    }

    if (self->mode == DRAIN_OPEN) {
        Arena4Drain_CollectEnemies__FP4Moby(self);
        Arena4Drain_DrownMobys__FP4Moby(self);
    }

    for (i = 0; i < 4; i++)
        CopyVec(&params->covers[i]->pos, &state->home);
    params->covers[0]->pos.x += state->opening;
    params->covers[1]->pos.z -= state->opening;
    params->covers[2]->pos.x -= state->opening;
    params->covers[3]->pos.z += state->opening;
}
