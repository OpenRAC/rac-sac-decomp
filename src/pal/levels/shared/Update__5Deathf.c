/* Update__5Deathf -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the dead player on the ground, fades the screen out once the death
 * animation is over, then asks for the level restart and ends all effects that
 * are still attached to the player.
 * The heights and the fall status found by the ground check are not used,
 * and neither is the result of the detach call.
 */

typedef struct Moby Moby;

typedef struct Effect Effect;

typedef struct DeathEffectVtable {
    char pad_00[0x10];
    short killOffset;               /* 0x10 */
    short killIndex;
    void (*kill)(void *self, Moby *moby);       /* 0x14 */
    short attachOffset;             /* 0x18 */
    short attachIndex;
    int (*attach)(void *self, Moby *moby);      /* 0x1C */
    short detachOffset;             /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, Moby *moby);      /* 0x24 */
} DeathEffectVtable;

struct Effect {
    Effect *next;                   /* 0x00 */
    int unk_04;
    const DeathEffectVtable *vtable;        /* 0x08 */
};

typedef struct EffectList {
    Effect *first;                  /* 0x00 */
} EffectList;

typedef int PLR_FALL_STATUS;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x74];
    float fallSpeed;                /* 0x0B0 */
    char pad_0B4[0x1AC];
    Moby *moby;                     /* 0x260 */
    int flags;                      /* 0x264 */
    char pad_268[0x10B];
    unsigned char field_373;        /* 0x373 */
    char pad_374[0x48];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0x1B0];
    EffectList effects;             /* 0x570 */
    char pad_574[0xC48];
    float field_11BC;           /* 0x11BC */
} PLAYER;

typedef struct PlayerStates {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} PlayerStates;

typedef struct Death {
    int unk_00;
    PlayerStates *machine;          /* 0x04 */
} Death;

extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(PLAYER *player, float *height,
    float tolerance, float rayHeight, float *waterHeight, PLR_FALL_STATUS *status, VEC3 *normal);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);

/* Stops and kills the effects of a list; an effect that is killed leaves the list. */
static __inline__ void KillAll(EffectList *list, Moby *moby)
{
    while (list->first != 0) {
        Effect *effect = list->first;

        effect->vtable->detach((char *)effect + effect->vtable->detachOffset, moby);
        effect->vtable->kill((char *)effect + effect->vtable->killOffset, moby);
    }
}

void Update__5Deathf(Death *self, float dt)
{
    PLAYER *player = self->machine->player;
    float height;
    float waterHeight;
    PLR_FALL_STATUS status;

    player->flags &= ~0x20;
    if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(player, &height, 0.5f, 0.7f, &waterHeight, &status, 0)) {
        player->fallSpeed -= 0.0062f - player->field_11BC;
        if (player->fallSpeed < -0.23f) {
            player->fallSpeed = -0.23f;
        }
        player->pos.y += player->fallSpeed;
    }
    player->field_373 = 1;
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            player->anim = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
            KillAll(&player->effects, player->moby);
        }
    }
}
