/* Kingpin_CanSeePlayer__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the kingpin's cone of sight falls on the player; a player disguised
 * as somebody else is not seen. The results of the two filter calls are not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/NightWatchmanShared_CanSeePlayer__FP4MobyPC15SpotlightParams.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct EnemyContentVtbl {
    char pad_00[0x10];
    short filterDelta;              /* 0x10 */
    short filterIndex;              /* 0x12 */
    int (*filter)(void *self, int keep, int add);   /* 0x14 */
} EnemyContentVtbl;

typedef struct KingpinVars {
    float health;                   /* 0x00 */
    const EnemyContentVtbl *vtbl;   /* 0x04 */
    char pad_08[0xA0];
    VEC3 eyePos;                    /* 0xA8 */
    VEC3 eyeDir;                    /* 0xB4 */
    char pad_C0[0xC];
    float sightCosine;              /* 0xCC */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[4];
    int flags;                      /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int HoloMonocleMark_AmITheMark__FP4Moby(Moby *self);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(const VEC3 *pos, const VEC3 *dir, float minCosine, Moby *target,
                                                   const VEC3 *head, const VEC3 *feet, int flag);

static __inline__ int IsDisguised(const PLAYER *player)
{
    return (player->flags >> 1) & 1;
}

static __inline__ void Raise(VEC3 *out, const VEC3 *in, float height)
{
    out->x = in->x;
    out->y = in->y + height;
    out->z = in->z;
}

static __inline__ void ChangeFilter(KingpinVars *vars, int keep, int add)
{
    vars->vtbl->filter((char *)vars + vars->vtbl->filterDelta, keep, add);
}

int Kingpin_CanSeePlayer__FP4Moby(Moby *self)
{
    KingpinVars *vars = self->vars;
    VEC3 head;
    VEC3 feet;
    int seen;

    if (IsDisguised(g_pActivePlayer) && !HoloMonocleMark_AmITheMark__FP4Moby(self))
        return 0;
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &feet);
    Raise(&head, &feet, 0.6f);
    ChangeFilter(vars, ~0, 8);
    seen = Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(&vars->eyePos, &vars->eyeDir, vars->sightCosine,
                                                    g_pActivePlayer->moby, &head, &feet, 0);
    ChangeFilter(vars, ~8, 0);
    return seen;
}
