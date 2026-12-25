/* PostAnimCallback__19ClankSuperKickBlastP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the particles of the rocket kick while the time of animation 0x70 is at most
 * 1/6, with another configuration when the player has gadget 0x27.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;
typedef struct ClankRocketData ClankRocketData;
typedef struct ClankRocketKickConfig ClankRocketKickConfig;

typedef struct PLAYER {
    char pad_000[0x180];
    VEC4 field_180;                 /* 0x180 */
    char pad_190[0xD0];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    unsigned int anim;              /* 0x3BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    ClankRocketData *data;          /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern const ClankRocketKickConfig D_L01_002AB3D0;
extern const ClankRocketKickConfig D_L01_002AB3F0;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void CLANK_EmitRocketKick__FP4MobyP4VEC4P15ClankRocketDataPC21ClankRocketKickConfig(
    Moby *moby, VEC4 *scale, ClankRocketData *data, const ClankRocketKickConfig *config);

void PostAnimCallback__19ClankSuperKickBlastP4Moby(State *self, Moby *moby)
{
    if (self->machine->player->anim == 0x70 && MOBY_GetMobyAnimTime__FPC4Moby(moby) <= 1.0f / 6.0f) {
        ClankRocketData *data = self->machine->data;

        if (GADGET_PlayerHasGadget__FUi(0x27)) {
            PLAYER *player = self->machine->player;

            CLANK_EmitRocketKick__FP4MobyP4VEC4P15ClankRocketDataPC21ClankRocketKickConfig(
                player->moby, &player->field_180, data, &D_L01_002AB3F0);
        } else {
            PLAYER *player = self->machine->player;

            CLANK_EmitRocketKick__FP4MobyP4VEC4P15ClankRocketDataPC21ClankRocketKickConfig(
                player->moby, &player->field_180, data, &D_L01_002AB3D0);
        }
    }
}
