/* ThrowTieTether_Break__FP4Moby -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a tether: draws a glow and throws sparks at the two points of every strand,
 * then hides the object and keeps it from coming back after a checkpoint.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x09];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x0E];
    struct TetherParams *params;    /* 0x54 */
    struct TetherState *state;      /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct TetherParams {
    Moby *anchors[3];               /* 0x00 */
} TetherParams;

typedef struct TetherState {
    char pad_000[0x248];
    float glowPosition[3][2];       /* 0x248, fraction of the way to the anchor */
    char pad_260[0x44];
    unsigned char strandCount;      /* 0x2A4 */
} TetherState;

extern unsigned int D_L01_003B0E38[2];  /* glow materials */
extern const unsigned int D_L01_002AE4E8[2];  /* glow colours */
extern const float D_L01_002AE4D8[2];         /* glow sizes */
extern struct { int value; } G_levelId;

extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *position, unsigned int material,
                                                    float width, float height, unsigned int color,
                                                    int layer, float angle, int flag);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *position);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void Lerp(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    float s = 1.0f - t;

    out->x = from->x * s + to->x * t;
    out->y = from->y * s + to->y * t;
    out->z = from->z * s + to->z * t;
}

void ThrowTieTether_Break__FP4Moby(Moby *self)
{
    TetherParams *params = self->params;
    TetherState *state = self->state;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < state->strandCount; i++) {
        for (j = 0; j < 2; j++) {
            VEC3 point;

            Lerp(&point, &self->position, &params->anchors[i]->position, state->glowPosition[i][j]);
            DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&point, D_L01_003B0E38[j], D_L01_002AE4D8[j],
                                                    D_L01_002AE4D8[j], D_L01_002AE4E8[j], 10, 0.0f, 0);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(31, &point);
        }
    }
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(31, &self->position);
    self->mode = 2;
    self->flags |= 0x420;
    if (G_levelId.value == 4) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
