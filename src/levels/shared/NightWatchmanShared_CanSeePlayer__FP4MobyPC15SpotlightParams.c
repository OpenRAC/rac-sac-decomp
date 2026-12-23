/* NightWatchmanShared_CanSeePlayer__FP4MobyPC15SpotlightParams -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the spotlight of a night watchman falls on the player; a
 * disguised player is never seen.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

struct EnemyContent;

typedef struct EnemyContentVtbl {
    char pad_00[0x10];
    short filterDelta;          /* 0x10 */
    short filterIndex;          /* 0x12 */
    void (*filter)(void *self, int keep, int add);  /* 0x14 */
} EnemyContentVtbl;

/* The part all enemies share: a virtual that changes the collision mask. */
typedef struct EnemyContent {
    float health;               /* 0x00 */
    const EnemyContentVtbl *vtbl;   /* 0x04 */
} EnemyContent;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;   /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    void *state;                /* 0x58 */
} Moby;

typedef struct SpotlightParams {
    int unk_00;                 /* 0x00 */
    float range;                /* 0x04 */
} SpotlightParams;

typedef struct NightWatchmanState {
    EnemyContent base;          /* 0x00 */
    VEC3 lightPos;              /* 0x08 */
    VEC3 lightDir;              /* 0x14 */
} NightWatchmanState;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[4];
    int flags;                  /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(const VEC3 *pos, const VEC3 *dir, float range, Moby *target,
                                                   const VEC3 *head, const VEC3 *feet, int flag);

static __inline__ void Raise(VEC3 *out, const VEC3 *in, float height)
{
    *out = *in;
    out->y += height;
}

static __inline__ void ChangeFilter(EnemyContent *content, int keep, int add)
{
    content->vtbl->filter((char *)content + content->vtbl->filterDelta, keep, add);
}

int NightWatchmanShared_CanSeePlayer__FP4MobyPC15SpotlightParams(Moby *self, const SpotlightParams *params)
{
    NightWatchmanState *state;
    EnemyContent *enemy;
    VEC3 feet;
    VEC3 head;
    int seen;

    if ((g_pActivePlayer->flags >> 1) & 1)
        return 0;
    state = self->state;
    enemy = 0;
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &feet);
    Raise(&head, &feet, 0.6f);
    if (self->type->collision->flags & 0x4000)
        enemy = self->state;
    ChangeFilter(enemy, ~0, 8);
    seen = Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(&state->lightPos, &state->lightDir, params->range,
                                                    g_pActivePlayer->moby, &head, &feet, 0);
    ChangeFilter(enemy, ~8, 0);
    return seen;
}
