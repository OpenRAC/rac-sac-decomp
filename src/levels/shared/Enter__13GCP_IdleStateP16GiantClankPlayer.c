/* Enter__13GCP_IdleStateP16GiantClankPlayer -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entering the idle state draws a random delay before the next idle gesture
 * and blends to the idle animation, keeping the current animation time when
 * the state machine is in one of its states or the animation's table entry asks
 * for it.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct AnimState {
    char pad_00[0x90];
    float time;             /* 0x90 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;        /* 0x48 */
} Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
    char pad_264[0x958];
    int activeAnim;         /* 0xBBC */
    char pad_BC0[0xC];
    State *activeState;     /* 0xBCC */
    char pad_BD0[0x18];
    State state_BE8;        /* 0xBE8 */
} GiantClankPlayer;

typedef struct GCP_AnimInfo {
    char pad_00[0xC];
    unsigned char keepTime; /* 0x0C */
    char pad_0D[0x3];
} GCP_AnimInfo;

typedef struct GCP_IdleState {
    char pad_00[0x4];
    float gestureDelay;     /* 0x04 */
} GCP_IdleState;

extern GCP_AnimInfo D_L05_00238370[];
extern int rand(void);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern float GCP_AnimGetTime__FP16GiantClankPlayer(GiantClankPlayer *player);

static __inline__ float RandRange(float min, float range)
{
    return rand() * 4.656613e-10f * range + min;
}

static __inline__ const GCP_AnimInfo *GetAnimInfo(int anim)
{
    return &D_L05_00238370[anim];
}

void Enter__13GCP_IdleStateP16GiantClankPlayer(GCP_IdleState *self, GiantClankPlayer *player)
{
    self->gestureDelay = RandRange(2.0f, 4.0f);
    if (player->activeAnim != 15) {
        if (player->activeState == &player->state_BE8) {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 15, player->moby->anim->time, 0.15f);
        } else if (GetAnimInfo(player->activeAnim)->keepTime) {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 15, GCP_AnimGetTime__FP16GiantClankPlayer(player), 0.15f);
        } else {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 15, 0.0f, 0.15f);
        }
    }
}
