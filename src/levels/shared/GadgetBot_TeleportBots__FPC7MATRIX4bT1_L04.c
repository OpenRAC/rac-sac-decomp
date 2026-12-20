/* GadgetBot_TeleportBots__FPC7MATRIX4bT1 -- 980 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player bot to the given matrix, retargets the game and enemy
 * targeting and the camera on it, and places the other bots of the stack
 * around the new position.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 fwd;                   /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Comp {
    char pad_00[0x38];
    char sm[0xE4];              /* 0x38 */
    char state[0x10];           /* 0x11C */
    char pad_12C[0xE0];
    unsigned int target;        /* 0x20C */
} Comp;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 fwd;                   /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    Comp *comp;                 /* 0x58 */
    char pad_5C[8];
    unsigned char flags;        /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct BotList {
    char pad_00[0xC];
    Moby *bots;                 /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;         /* 0x3C */
} BotList;

typedef struct BotStack {
    Moby *bots[3];              /* 0x00 */
    VEC3 pos;                   /* 0x0C */
    char pad_18[8];
    unsigned char count;        /* 0x20 */
} BotStack;

typedef struct TeleportTarget {
    VEC3 a;
    VEC3 b;
    VEC3 c;
} TeleportTarget;

extern char D_L04_00289A14[];
extern unsigned char D_L04_00289A1D;
extern BotList *D_L04_00289A20;
extern BotStack D_L04_003D26B0;
extern TeleportTarget D_L04_003D2638;
extern VEC3 G_ZeroVector;

extern void GBNavArea_RemoveBot__FP4Moby(Moby *m);
extern void GadgetBot_Moved__FP4Moby(Moby *m);
extern void GAMETARGET_SetTargetMatrix__FPC7MATRIX4(Moby *m);
extern void GAMETARGET_SetTargetMoby__FP4Moby(Moby *m);
extern void GAMETARGET_SetTargetPos__FPC4VEC3(VEC3 *p);
extern void ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(unsigned int id, Moby *m);
extern void ENEMYTARGET_SetTargetPos__FUiPC4VEC3(unsigned int id, VEC3 *p);
extern void ENEMYTARGET_SetTargetMoby__FUiP4Moby(unsigned int id, Moby *m);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(VEC3 *d, int a, float f, int blend);
extern int GadgetBot_GetNumBotsOnStack__Fv(void);
extern int GadgetBot_IsPlayerOnStack__Fv(void);
extern int GadgetBot_IsInStack__FP4Moby(Moby *m);
extern void SetActiveState__12StateMachineP5State(void *sm, void *state);
extern void GadgetBot_PlaceBotsAroundPlayer__Fb(int b);
extern void MOBY_Moved__FP4Moby(Moby *m);

static __inline__ void CopyVec3(VEC3 *d, VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void MulAdd(VEC3 *out, VEC3 *a, VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

void GadgetBot_TeleportBots__FPC7MATRIX4bT1(MATRIX4 *m, int a1, int a2)
{
    Moby *player;
    Comp *comp;
    VEC3 *fwd;
    VEC3 *pos;
    unsigned int i;
    Moby *bot;

    if (*(Moby **)D_L04_00289A14 == 0)
        return;
    if (D_L04_00289A1D)
        GBNavArea_RemoveBot__FP4Moby(*(Moby **)D_L04_00289A14);
    player = *(Moby **)D_L04_00289A14;
    comp = player->comp;
    player->fwd.x = m->fwd.x;
    player->fwd.y = m->fwd.y;
    player->fwd.z = m->fwd.z;
    player->fwd.w = m->fwd.w;
    player->right.x = m->right.x;
    player->right.y = m->right.y;
    player->right.z = m->right.z;
    player->right.w = m->right.w;
    player->up.x = m->up.x;
    player->up.y = m->up.y;
    player->up.z = m->up.z;
    player->up.w = m->up.w;
    player->pos.x = m->pos.x;
    player->pos.y = m->pos.y;
    player->pos.z = m->pos.z;
    player->pos.w = m->pos.w;
    fwd = (VEC3 *)&m->fwd;
    pos = (VEC3 *)&player->pos;
    CopyVec3(&D_L04_003D2638.a, fwd);
    CopyVec3(&D_L04_003D2638.b, fwd);
    CopyVec3(&D_L04_003D2638.c, &G_ZeroVector);
    GadgetBot_Moved__FP4Moby(*(Moby **)D_L04_00289A14);
    GAMETARGET_SetTargetMatrix__FPC7MATRIX4(player);
    GAMETARGET_SetTargetMoby__FP4Moby(player);
    GAMETARGET_SetTargetPos__FPC4VEC3(pos);
    ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(comp->target, player);
    ENEMYTARGET_SetTargetPos__FUiPC4VEC3(comp->target, pos);
    ENEMYTARGET_SetTargetMoby__FUiP4Moby(comp->target, player);
    CAMDRIVER_Reset__Fv();
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(fwd, 0x7D00, 1.0f, 3);

    if (GadgetBot_GetNumBotsOnStack__Fv() != 0) {
        if (D_L04_003D26B0.count < 3) {
            if (GadgetBot_IsPlayerOnStack__Fv()) {
                for (i = 0; i < D_L04_00289A20->count; i++) {
                    bot = &D_L04_00289A20->bots[i];
                    if ((bot->flags & 1) && !GadgetBot_IsInStack__FP4Moby(bot)) {
                        MulAdd((VEC3 *)&bot->pos, (VEC3 *)&m->pos, (VEC3 *)&m->right, -0.275f);
                    }
                }
            } else {
                MulAdd(&D_L04_003D26B0.pos, (VEC3 *)&m->pos, (VEC3 *)&m->right, -0.275f);
                SetActiveState__12StateMachineP5State(comp->sm, comp->state);
            }
        }

        CopyVec3(&D_L04_003D26B0.pos, (VEC3 *)&m->pos);
        for (i = 0; i < D_L04_003D26B0.count; i++) {
            if (D_L04_003D26B0.bots[i] != 0) {
                if (D_L04_00289A1D)
                    GBNavArea_RemoveBot__FP4Moby(D_L04_003D26B0.bots[i]);
                CopyVec3((VEC3 *)&D_L04_003D26B0.bots[i]->pos, (VEC3 *)&m->pos);
                MOBY_Moved__FP4Moby(D_L04_003D26B0.bots[i]);
            }
        }
    } else {
        SetActiveState__12StateMachineP5State(comp->sm, comp->state);
        GadgetBot_PlaceBotsAroundPlayer__Fb(a2);
    }
}
