/* PostAnimCallback__5GlideP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the rocket flames of Clank's boots while he glides.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;
typedef struct ClankRocketData ClankRocketData;
typedef struct ClankRocketConfig ClankRocketConfig;

typedef struct GlidePlayer {
    char pad_000[0x180];
    VEC4 field_180;    /* 0x180 */
    char pad_190[0xD0];
    Moby *moby;        /* 0x260 */
} GlidePlayer;

typedef struct GlideMachine {
    char pad_00[0xC];
    ClankRocketData *rockets; /* 0xC */
    GlidePlayer *player;      /* 0x10 */
} GlideMachine;

typedef struct Glide {
    char pad_00[0x4];
    GlideMachine *machine; /* 0x4 */
} Glide;

extern const ClankRocketConfig D_L01_002AB390;
extern void CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(Moby *moby, VEC4 *velocity, ClankRocketData *data, const ClankRocketConfig *config);

void PostAnimCallback__5GlideP4Moby(Glide *self, Moby *moby)
{
    GlideMachine *machine = self->machine;
    GlidePlayer *player = machine->player;

    CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(player->moby, &player->field_180, machine->rockets, &D_L01_002AB390);
}
