/* OperaMothra_DrawLaserBursts__FPC18DRAW_RenderContextPv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the bursts at both ends of the laser of the mothra.
 */

struct DRAW_RenderContext;
struct SecurityLaserEndBurstConfig;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MothraState {
    char pad_00[0x140];
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
} MothraState;

typedef struct Moby {
    char pad_00[0x58];
    MothraState *state;             /* 0x58 */
} Moby;

extern const char D_L18_0024D078[];

extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(
    const struct DRAW_RenderContext *context, const VEC3 *pos, const struct SecurityLaserEndBurstConfig *config);

void OperaMothra_DrawLaserBursts__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data)
{
    MothraState *state = ((Moby *)data)->state;
    const struct SecurityLaserEndBurstConfig *config = (const struct SecurityLaserEndBurstConfig *)D_L18_0024D078;

    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(context, &state->laserStart, config);
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(context, &state->laserEnd, config);
}
