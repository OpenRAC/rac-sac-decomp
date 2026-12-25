/* Update__18ClankSuperKickFallf -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the fall after a super kick like every fall, keeps the player at his checked
 * place above ground and changes to the common falling animation when the kick is over.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;
typedef struct StrafeAnimations StrafeAnimations;
typedef int PLR_FALL_STATUS;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x134];
    VEC3 lastPos;                   /* 0x170 */
    char pad_17C[0x5C];
    float height;                   /* 0x1D8 */
    char pad_1DC[0x84];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0x7D8];
    int fall;                       /* 0xB98, first word of the falling state */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern void SharedUpdate__4FallfPC16StrafeAnimations(void *fall, float dt, const StrafeAnimations *anims);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    PLAYER *player, float *ground, float top, float depth, float *water, PLR_FALL_STATUS *status, VEC3 *normal);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

void Update__18ClankSuperKickFallf(State *self, float dt)
{
    PLAYER *player = self->machine->player;
    float ground;
    float water;
    PLR_FALL_STATUS status;

    SharedUpdate__4FallfPC16StrafeAnimations(&player->fall, dt, 0);
    if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
            player, &ground, player->pos.y - player->height + 0.5f, 0.7f, &water, &status, 0)) {
        player->pos.x = player->lastPos.x;
        player->pos.z = player->lastPos.z;
    } else if (status == 2) {
        return;
    }
    if (player->anim == 0x6F && MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1))
        PlayAnim(player, 4, 0.15f);
}
