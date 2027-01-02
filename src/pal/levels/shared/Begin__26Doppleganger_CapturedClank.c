/* Begin__26Doppleganger_CapturedClank -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Clears two values of the owner, blends to its capture animation and fails the mission because
 * Clank was caught.
 */

typedef struct Moby Moby;
typedef struct CLANK CLANK;

struct StateOwner {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
};

struct StateMachine {
    unsigned char pad_00[0x0C];     /* 0x00 */
    struct StateOwner *owner;       /* 0x0C */
    Moby *moby;                     /* 0x10 */
};

struct State {
    unsigned char pad_00[4];        /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
};

extern CLANK *g_pActivePlayer;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(CLANK *clank, Moby *moby, int text);

void Begin__26Doppleganger_CapturedClank(struct State *self)
{
    struct StateOwner *owner = self->machine->owner;
    Moby *moby = self->machine->moby;

    owner->field_00 = 0.0f;
    owner->field_04 = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, owner->field_00);
    CLANK_MissionFailed__FP5CLANKP4Mobyi(g_pActivePlayer, moby, 0xA66);
}
