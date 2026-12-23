/* Begin__10Piggy_Bite -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the bite animation at a raised playback speed.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

typedef struct PiggyBiteData {
    unsigned char hasBitten;        /* 0x00 */
} PiggyBiteData;

typedef struct StateMachine {
    char pad_00[0xC];
    PiggyBiteData *data;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Bite {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Bite;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__10Piggy_Bite(Piggy_Bite *self)
{
    Moby *moby = self->machine->moby;
    PiggyBiteData *data = self->machine->data;

    data->hasBitten = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = 2.5f;
}
