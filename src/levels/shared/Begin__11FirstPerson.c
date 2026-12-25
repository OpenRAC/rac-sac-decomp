/* Begin__11FirstPerson -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters first person from the identity orientation and blends the player's
 * moby to its first animation.
 */

typedef struct Moby Moby;

typedef struct MATRIX3 {
    float m[9];                     /* 0x00 */
} MATRIX3;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int unk_3BC;                    /* 0x3BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct FirstPerson {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} FirstPerson;

extern MATRIX3 g_identityMatrix3;
extern void FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(PLAYER *player, const MATRIX3 *orientation,
                                                     float a, float b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

void Begin__11FirstPerson(FirstPerson *self)
{
    PLAYER *player = self->machine->player;

    FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(player, &g_identityMatrix3, 0.25f, 0.4f);
    player->unk_3BC = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.15f, 0, 1, 0.0f);
}
