/* GadgetBotRappel_Init__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a rappel point of the gadget bot: hooks its animation callback, picks
 * the travel speeds for its mode and spawns the rope.
 */

struct ForceRope;

typedef struct RappelState {
    float speed;                    /* 0x00 */
    float accel;                    /* 0x04 */
    int unk_08;
    struct ForceRope *rope;         /* 0x0C */
    struct RappelEffect *effects;   /* 0x10 */
    unsigned int sound;             /* 0x14 */
} RappelState;

typedef struct ForceRopeConfig { int data[4]; } ForceRopeConfig;
struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    RappelState *state;             /* 0x58 */
} Moby;

extern const ForceRopeConfig D_L01_002AC0E8;
extern const ForceRopeConfig D_L01_002AC0F8;
extern void GadgetBotRappel_PostAnimCallback__FP4Moby(Moby *moby);
extern struct ForceRope *ForceRope_Spawn__FP4MobyPC15ForceRopeConfig(Moby *moby, const ForceRopeConfig *config);

int GadgetBotRappel_Init__FP4Moby(Moby *moby)
{
    RappelState *state = moby->state;

    moby->anim->postAnim = GadgetBotRappel_PostAnimCallback__FP4Moby;
    state->effects = 0;
    state->unk_08 = 0;
    if (moby->mode == 7) {
        state->speed = 0.09f;
        state->accel = 0.029f;
        state->rope = ForceRope_Spawn__FP4MobyPC15ForceRopeConfig(moby, &D_L01_002AC0F8);
        moby->mode = 2;
    } else {
        state->speed = 0.25f / 50.0f;
        state->accel = 0.5f / 50.0f;
        state->rope = ForceRope_Spawn__FP4MobyPC15ForceRopeConfig(moby, &D_L01_002AC0E8);
    }
    state->sound = 0;
    return 1;
}
