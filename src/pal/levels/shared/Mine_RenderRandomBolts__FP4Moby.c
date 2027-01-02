/* Mine_RenderRandomBolts__FP4Moby -- 720 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the glow at the end of each active bolt, drops bolts that end too far away or while
 * Ratchet jumps, and starts a new bolt once the pause is over.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DrawMaterial {
    unsigned int handle;            /* 0x00 */
} DrawMaterial;

typedef struct Electric_Data Electric_Data;

typedef struct MineState {
    char pad_000[0x40];
    unsigned int level;             /* 0x040 */
    char pad_044[0x14];
    Electric_Data *bolts[8];        /* 0x058 */
    VEC3 boltPositions[8];          /* 0x078 */
    int boltTimers[8];              /* 0x0D8 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    MineState *state;               /* 0x58 */
} Moby;

extern const VEC3 D_L03_002D1CF8;
extern DrawMaterial g_mSparkDrawMaterial;

extern int rand(void);
extern int RATCHET_IsJumping__Fv(void);
extern int Mine_GetRandomBolt__FP4MobyUi(Moby *self, unsigned int bolt);
extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void DRAW_DeferDraw2DCardUV__FPC4VEC3UiffUiiffff(const VEC3 *position, unsigned int material,
    float width, float height, unsigned int color, int layer, float u0, float u1, float v0, float v1);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int GetBoltCount(const MineState *state)
{
    unsigned int limit = 3;

    return *Min(&state->level, &limit) + 5;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Accumulate(VEC3 *v, const VEC3 *add)
{
    v->x += add->x;
    v->y += add->y;
    v->z += add->z;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void Mine_RenderRandomBolts__FP4Moby(Moby *self)
{
    MineState *state = self->state;
    unsigned int i;

    for (i = 0; i < GetBoltCount(state); i++) {
        if (state->bolts[i] == 0) {
            continue;
        }
        if (state->boltTimers[i] > 0) {
            VEC3 position;

            if (RATCHET_IsJumping__Fv()
                || DistanceSq(&self->position, &state->boltPositions[i]) > 16.0f) {
                state->boltTimers[i] = 0;
            }
            state->boltTimers[i]--;
            position = D_L03_002D1CF8;
            Accumulate(&position, &state->boltPositions[i]);
            DRAW_DeferDraw2DCardUV__FPC4VEC3UiffUiiffff(&position, g_mSparkDrawMaterial.handle, 0.5f, 0.5f,
                0xFFFFFFFF, 100, 0.0f, 1.0f, 0.0f, 0.5f);
        } else if (state->boltTimers[i] <= -17.0f && !RATCHET_IsJumping__Fv()) {
            if (!Mine_GetRandomBolt__FP4MobyUi(self, i)) {
                continue;
            }
            state->boltTimers[i] = rand() % 15 + 10;
        } else {
            Copy(&state->boltPositions[i], &self->position);
            state->boltTimers[i]--;
        }
        Electric_Update__FP13Electric_Data(state->bolts[i]);
    }
}
