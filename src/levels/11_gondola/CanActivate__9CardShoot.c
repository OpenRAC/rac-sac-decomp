/* CanActivate__9CardShoot -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Jack can throw cards now: the distance to the player's enemy
 * target has to lie within the range of the card attack, widened by its margin,
 * and the line from a point above Jack's position to Jack's own target point has
 * to be clear. Flag 8 of Jack's grid entry is set during that line test.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

/* A moving object's entry in the world grid. */
typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} WorldGridTransientLink;

typedef struct JackState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
} JackState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    JackState *state;               /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int enemyTarget;       /* 0x2A4 */
} PLAYER;

typedef struct AttackConfig {
    float minRange;                 /* 0x00 */
    float maxRange;                 /* 0x04 */
    float margin;                   /* 0x08 */
} AttackConfig;

typedef struct Brain {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} Brain;

typedef struct CardShoot {
    void *next;                     /* 0x00 */
    Brain *brain;                   /* 0x04 */
} CardShoot;

extern PLAYER *g_pActivePlayer;
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int towardsCamera, int useDefaultHeight);
extern AttackConfig *JackShared_GetCardAttackConfig__Fv(void);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Square(float x)
{
    return x * x;
}

/* The answer of a test, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

/* Tests a line while flag 8 of the grid entry is set. */
static __inline__ Bool IsShotClearWithFlag(WorldGridTransientLink *link, const VEC3 *from, const VEC3 *to)
{
    unsigned char clear;
    Bool result;

    link->flags |= 8;
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(from, to, 0);
    link->flags &= ~8;
    result.value = clear != 0;
    return result;
}

int CanActivate__9CardShoot(CardShoot *self)
{
    Moby *moby = self->brain->moby;
    JackState *state = moby->state;
    float distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(g_pActivePlayer->enemyTarget, &moby->pos);
    VEC3 from;
    VEC3 to;
    AttackConfig *config;
    Bool canThrow;

    Copy(&from, &moby->pos);
    from.y += 1.2f;
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &to, 0, 0);
    config = JackShared_GetCardAttackConfig__Fv();
    canThrow.value = 0;
    if (Square(config->minRange - config->margin) < distSq && distSq < Square(config->maxRange + config->margin))
        canThrow = IsShotClearWithFlag(&state->link, &from, &to);
    return canThrow.value;
}
