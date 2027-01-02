/* CanActivate__13CPShootTarget -- 388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether the pirate may shoot at its target: it has no leak to shoot at,
 * the giant aims at it, it was hit a moment ago, or the target is near enough.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct PirateContent *state;    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct State *active;           /* 0x04 */
    struct State *next;             /* 0x08 */
    void *transient;                /* 0x0C */
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
    float timer;                    /* 0x0C */
    float activeTime;               /* 0x10 */
} State;

typedef struct PirateContent {
    char pad_00[0x54];
    State getHit;                   /* 0x054 */
    char pad_68[0xA8];
    unsigned int target;            /* 0x110 */
    float scale;                    /* 0x114 */
    unsigned int hitFrame;          /* 0x118 */
} PirateContent;

typedef struct PLAYER {
    char pad_00[0x3B4];
    Moby *blaster;                  /* 0x3B4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
/* Limit of the time the behaviour may go on. */
typedef struct ShootLimit {
    float time;                     /* 0x00 */
} ShootLimit;

extern ShootLimit D_L27_0020B668;
extern const VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern Moby *CactusPirate_GetShootPos__FP4Moby(Moby *moby);
extern int GCP_IsStunned__FP6PLAYER(PLAYER *player);
extern Moby *GiantQwarkBlaster_GetTarget__FP4Moby(Moby *blaster);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

/* The behaviour runs, or it comes next after the reaction to a hit. */
static __inline__ int IsShooting(const State *self, const PirateContent *content)
{
    int shooting = 0;

    if (self->machine->active == self
        || (self->machine->next == self && self->machine->active == &content->getHit))
        shooting = 1;
    return shooting;
}

int CanActivate__13CPShootTarget(State *self)
{
    Moby *moby = self->machine->owner;
    PirateContent *content = moby->state;
    float range;
    PLAYER *player;

    if (moby->mode != 1 && moby->mode != 2)
        return 0;
    if (!CactusPirate_GetShootPos__FP4Moby(moby))
        return 1;
    player = g_pActivePlayer;
    if (GCP_IsStunned__FP6PLAYER(player))
        return 0;
    if (player->blaster != 0 && GiantQwarkBlaster_GetTarget__FP4Moby(player->blaster) == moby)
        return 1;
    if (g_frameCount - content->hitFrame < 75)
        return 1;
    if (IsShooting(self, content)) {
        self->activeTime += 1.0f / 25.0f;
        if (self->activeTime >= D_L27_0020B668.time)
            return 0;
        range = 625.0f;
    } else {
        range = 169.0f;
    }
    return DistanceSquaredXZ(ENEMYTARGET_GetTargetPos__FUi(content->target), &moby->pos) <= range;
}
