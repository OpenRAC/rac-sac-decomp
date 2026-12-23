/* Update__17TakeDownClankFailf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits the player once, at the moment Klunk's animation passes the point of
 * impact, and gives the controls back.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x0 */
    StateMachine *machine;          /* 0x4 */
} State;

extern PLAYER *g_pActivePlayer;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int enemy, unsigned int attack,
                                                        VEC3 *direction, VEC3 *position, Moby *attacker);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void Update__17TakeDownClankFailf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    float previous = time - dt * moby->anim->speed;

    if (previous < 0.4f && time >= 0.4f) {
        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer->moby, 0xDD406F08, 0xA991ADDD, 0, &moby->pos, moby);
        CONTROLLER_SetActiveContext__FUi(2);
    }
}
