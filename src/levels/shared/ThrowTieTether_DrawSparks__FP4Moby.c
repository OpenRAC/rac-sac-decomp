/* ThrowTieTether_DrawSparks__FP4Moby -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the two glows of every strand along it, starting them again at a random end when
 * they run off, and draws them.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    struct TetherParams *params;    /* 0x54 */
    struct TetherState *state;      /* 0x58 */
} Moby;

typedef struct TetherParams {
    Moby *anchors[3];               /* 0x00 */
} TetherParams;

typedef struct TetherState {
    char pad_000[0x248];
    float glowPosition[3][2];       /* 0x248, fraction of the way to the anchor */
    float glowSpeed[3][2];          /* 0x260 */
    char pad_278[0x04];
    VEC3 ends[3];                   /* 0x27C, loose ends of the strands */
    char pad_2A0[0x04];
    unsigned char strandCount;      /* 0x2A4 */
} TetherState;

extern unsigned int D_L01_003B0E38[2];        /* glow materials */
extern const unsigned int D_L01_002AE4E8[2];  /* glow colours */
extern const float D_L01_002AE4D8[2];         /* glow sizes */

extern int rand(void);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *position, unsigned int material,
                                                   float width, float height, unsigned int color,
                                                   int layer, float angle, int flag);

static __inline__ void Lerp(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    float s = 1.0f - t;

    out->x = from->x * s + to->x * t;
    out->y = from->y * s + to->y * t;
    out->z = from->z * s + to->z * t;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

/* Returns a random speed in either direction. */
static __inline__ float RandomSpeed(float base, float range)
{
    float speed = rand() * 4.65661287e-10f * range;
    int sign = RandomInt(2);

    return (speed + base) * (sign * 2.0f + -1.0f);
}

void ThrowTieTether_DrawSparks__FP4Moby(Moby *self)
{
    TetherParams *params = self->params;
    TetherState *state = self->state;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < state->strandCount; i++) {
        for (j = 0; j < 2; j++) {
            VEC3 point;

            state->glowPosition[i][j] += state->glowSpeed[i][j];
            if (state->glowPosition[i][j] > 1.0f || state->glowPosition[i][j] < 0.0f) {
                state->glowPosition[i][j] = (rand() & 1) ? 1.0f : 0.0f;
                state->glowSpeed[i][j] = RandomSpeed(0.005f, 0.03f - 0.005f);
            }
            Lerp(&point, &state->ends[i], &params->anchors[i]->pos, state->glowPosition[i][j]);
            DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&point, D_L01_003B0E38[j], D_L01_002AE4D8[j],
                                                    D_L01_002AE4D8[j], D_L01_002AE4E8[j], 10, 0.0f, 0);
        }
    }
}
