/* Begin__6GetHit -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hit reaction animation on the character's moby and records
 * it as the current one.
 */

typedef struct Moby Moby;

typedef struct Character {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
} Character;

typedef struct StateMachine {
    char pad_00[0x10];
    Character *character;           /* 0x10 */
} StateMachine;

typedef struct GetHit {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GetHit;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__6GetHit(GetHit *self)
{
    Character *character = self->machine->character;

    character->anim = 9;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(character->moby, 9, 0.15f, 0, 1, 0.0f);
}
