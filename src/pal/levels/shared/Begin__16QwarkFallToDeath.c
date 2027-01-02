/* Begin__16QwarkFallToDeath -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blends the hero to the animation of falling to his death and sets a value of
 * his moby to ten.
 */

typedef struct Moby {
    unsigned char pad_00[0x70];     /* 0x00 */
    float field_70;                 /* 0x70 */
} Moby;

struct Hero {
    unsigned char pad_00[0x260];    /* 0x000 */
    Moby *moby;                     /* 0x260 */
    unsigned char pad_264[0x158];   /* 0x264 */
    int anim;                       /* 0x3BC */
};

struct StateMachine {
    unsigned char pad_00[0x10];     /* 0x00 */
    struct Hero *hero;              /* 0x10 */
};

struct State {
    unsigned char pad_00[4];        /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
};

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Begin__16QwarkFallToDeath(struct State *self)
{
    struct Hero *hero = self->machine->hero;

    hero->anim = 4;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(hero->moby, 4, 0.15f, 0, 1, 0.0f);
    hero->moby->field_70 = 10.0f;
}
