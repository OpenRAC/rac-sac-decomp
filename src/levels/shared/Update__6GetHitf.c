/* Update__6GetHitf -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player toward whoever hit him during the first part of the hit
 * animation; later the idle update runs when the stick is pushed. Ends with the
 * common ground update.
 */

typedef struct Moby {
    char pad_00[0x48];
    char *mixer;                    /* 0x48 */
} Moby;

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct PlayerInput {
    char pad_00[0x10];
    float amount;                   /* 0x10 */
} PlayerInput;

typedef struct PLAYER {
    char pad_000[0x80];
    PlayerInput input;              /* 0x080 */
    char pad_094[0x1CC];
    Moby *moby;                     /* 0x260 */
    unsigned int flags;             /* 0x264 */
    char pad_268[0x2C];
    float unk_294;                  /* 0x294 */
    char pad_298[0x8F4];
    State idle;                     /* 0xB8C */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern void Update__4Idlef(State *self, float dt);
extern void PLAYER_FaceDamager__FP6PLAYERff(PLAYER *player, float startTime, float speed);
extern void CLANK_UpdateOnGround__FP5CLANK(PLAYER *player);

void Update__6GetHitf(State *self, float dt)
{
    PLAYER *player = self->machine->player;
    PlayerInput *input = &player->input;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

    if (!ANIM_IsBlending__FPC10ANIM_Mixer(player->moby->mixer) && time > 0.4f) {
        if (input->amount >= 0.1f) {
            Update__4Idlef(&player->idle, dt);
        }
    } else {
        PLAYER_FaceDamager__FP6PLAYERff(player, 1.0f / 3.0f, player->unk_294);
    }
    player->flags |= 2;
    CLANK_UpdateOnGround__FP5CLANK(player);
}
