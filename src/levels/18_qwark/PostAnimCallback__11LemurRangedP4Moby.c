/* PostAnimCallback__11LemurRangedP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the lemur's shot once, when its attack animation reaches the release
 * frame: from the hand bone towards a point two units above the player.
 * As in the retail, the height of that point is stored twice: copied, then raised.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC3A {
    VEC3 v __attribute__((aligned(16)));
} VEC3A;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct LemurRangedVars {
    unsigned char fired;            /* 0x00 */
} LemurRangedVars;

typedef struct StateMachine {
    char pad_00[0x0C];
    LemurRangedVars *vars;          /* 0x0C */
} StateMachine;

typedef struct LemurRanged {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} LemurRanged;

extern PLAYER *g_pActivePlayer;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void OperaLemurShot_Spawn__FPC4VEC3T0P4MobyPC4VEC4(const VEC3 *from, const VEC3 *to, Moby *owner, const VEC4 *dir);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__11LemurRangedP4Moby(LemurRanged *self, Moby *moby)
{
    LemurRangedVars *vars = self->machine->vars;

    if (!vars->fired && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 19.0f / 30.0f) {
        VEC3A target;
        VEC3A hand;

        CopyVec3(&target.v, &g_pActivePlayer->pos);
        target.v.y += 2.0f;
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &hand.v, 22, 1, 0);
        OperaLemurShot_Spawn__FPC4VEC3T0P4MobyPC4VEC4(&hand.v, &target.v, moby, &moby->right);
        vars->fired = 1;
    }
}
