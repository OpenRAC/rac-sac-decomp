/* NightWatchmanMobile_CanSeePlayer__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the flashlight of a patrolling night watchman falls on the
 * player. A disguised player is never seen, but earns stealth credit.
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

struct Flashlight;

typedef struct NightWatchmanMobileContent {
    EnemyContent base;          /* 0x00 */
    VEC3 eyePos;                /* 0x08 */
    char pad_14[0x54];
    struct Flashlight *flashlight;  /* 0x68 */
} NightWatchmanMobileContent;

typedef struct PLAYER {
    char pad_00[0x268];
    int flags;                  /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Flashlight_Detect__FP10FlashlightPC4VEC3N21b(struct Flashlight *flashlight, const VEC3 *eye,
                                                       const VEC3 *head, const VEC3 *feet, int flag);
extern void CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(Moby *moby, float amount);

static __inline__ void Raise(VEC3 *out, const VEC3 *in, float height)
{
    *out = *in;
    out->y += height;
}

static __inline__ void ChangeFilter(EnemyContent *content, int keep, int add)
{
    content->vtbl->filter((char *)content + content->vtbl->filterDelta, keep, add);
}

int NightWatchmanMobile_CanSeePlayer__FP4Moby(Moby *self)
{
    NightWatchmanMobileContent *content = self->state;
    EnemyContent *enemy = 0;
    VEC3 feet;
    VEC3 head;
    int seen;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &feet);
    Raise(&head, &feet, 0.6f);
    if (self->type->collision->flags & 0x4000)
        enemy = self->state;
    ChangeFilter(enemy, ~0, 8);
    seen = Flashlight_Detect__FP10FlashlightPC4VEC3N21b(content->flashlight, &content->eyePos, &head, &feet, 0);
    ChangeFilter(enemy, ~8, 0);
    if ((g_pActivePlayer->flags >> 1) & 1) {
        if (seen)
            CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(self, 1.0f);
        seen = 0;
    }
    return seen;
}
