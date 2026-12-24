/* Wrench_AddGlow__FP4MobyUi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces the glow of the wrench by six glow sprites of the given colour
 * along its head.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct WrenchState {
    char pad_00[0xE0];
    void *glow[6];                  /* 0xE0 */
} WrenchState;

typedef struct Moby {
    char pad_00[0x58];
    WrenchState *state;             /* 0x58 */
} Moby;

extern const VEC4 D_L03_002D8928[6];

extern void Wrench_RemoveGlow__FP4Moby(Moby *moby);
extern void *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
    int life, float size, float growth, unsigned int color, Moby *moby, const VEC4 *offset,
    int bone, unsigned int texture, float fade, int blendMode, int flag);

static __inline__ void *SpawnGlow(Moby *moby, unsigned int color, const VEC4 *offset)
{
    return MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
        0, 0.2f, 0.0f, color, moby, offset, -1, 0xBB, -1.0f, 3, 0);
}

void Wrench_AddGlow__FP4MobyUi(Moby *self, unsigned int color)
{
    WrenchState *state = self->state;
    unsigned int i;

    Wrench_RemoveGlow__FP4Moby(self);
    for (i = 0; i < 6; i++)
        state->glow[i] = SpawnGlow(self, color, &D_L03_002D8928[i]);
}
