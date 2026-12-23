/* WindWall_Draw__FPC18DRAW_RenderContextPv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates and draws the eight layers of the wind wall, each with its own
 * configuration.
 */

#define WINDWALL_LAYERS 8

typedef struct WindWallLayer {
    char pad_00[0x10];
} WindWallLayer;

typedef struct WindWallLayerConfig {
    char pad_00[0x34];
} WindWallLayerConfig;

typedef struct WindWallState {
    WindWallLayer layers[WINDWALL_LAYERS]; /* 0x00 */
    float field_80;                        /* 0x80 */
    char pad_84[0xC];
    float field_90;                        /* 0x90 */
    char pad_94[4];
    float field_98;                        /* 0x98 */
} WindWallState;

typedef struct Moby {
    char pad_00[0x58];
    WindWallState *state; /* 0x58 */
} Moby;

struct DRAW_RenderContext;

extern const WindWallLayerConfig D_L30_0039E6F8[WINDWALL_LAYERS];
extern void WindWall_UpdateAndDrawLayer__FP13WindWallLayerPC19WindWallLayerConfigfff(
    WindWallLayer *layer, const WindWallLayerConfig *config, float a, float b, float c);

void WindWall_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data)
{
    WindWallState *state = ((Moby *)data)->state;
    unsigned int i;

    for (i = 0; i < WINDWALL_LAYERS; i++) {
        WindWall_UpdateAndDrawLayer__FP13WindWallLayerPC19WindWallLayerConfigfff(
            &state->layers[i], &D_L30_0039E6F8[i], state->field_98, state->field_90, state->field_80);
    }
}
