/* Update__11FirstPersonf -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs first person for a frame, with the ammunition counter shown while a gun
 * matrix is set, and changes to the state at 0xB98 when the ground is too far
 * away or its test reports 1, 2 or 5.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtable;             /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x224];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x14C];
    MATRIX4 *gunMatrix;             /* 0x3B4 */
    char pad_3B8[0x7E0];
    State unk_B98;                  /* 0xB98 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern void HUD_ShowAmmoCounter__Fi(int frames);
extern void FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(PLAYER *player, MATRIX4 *matrix);
extern int PLAYER_distToGround__FPfP4VEC4f(float *distance, VEC4 *pos, float radius);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);

void Update__11FirstPersonf(State *self, float deltaTime)
{
    PLAYER *player = self->machine->player;
    float distance;
    int ground;

    player->abilities |= 0x20;
    if (player->gunMatrix != 0) {
        HUD_ShowAmmoCounter__Fi(75);
        FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(player, player->gunMatrix);
    } else {
        FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(player, 0);
    }
    player->abilities |= 2;
    ground = PLAYER_distToGround__FPfP4VEC4f(&distance, &player->pos, 0.1f);
    if (ground == 1 || ground == 5 || ground == 2 || distance >= 0.2f)
        SetActiveState__12StateMachineP5State(self->machine, &player->unk_B98);
}
