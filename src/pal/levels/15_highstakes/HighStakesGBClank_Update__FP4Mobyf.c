/* HighStakesGBClank_Update__FP4Mobyf -- 904 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays Clank's idle animations, keeps the boss bar on his health and runs the
 * timer of the current hit reaction, moving the electric arcs during a shock.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ClankState {
    void *effects;                 /* 0x00 */
    float health;                  /* 0x04 */
    float maxHealth;               /* 0x08 */
    float shownHealth;             /* 0x0C */
    struct Electric_Data *electric[10];  /* 0x10 */
    VEC3 electricEnds[10];         /* 0x38 */
    unsigned int shockSound;       /* 0xB0 */
} ClankState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;            /* 0x45 */
    char pad_46[0x12];
    ClankState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                   /* 0x70 */
} Moby;

extern unsigned int D_L15_00298658[];
extern unsigned char D_L15_00259810;
extern char D_L15_00298620[];
extern VEC3 D_L15_00298530[];
extern VEC3 D_L15_002985A8[];

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_Update__FP13Electric_Data(struct Electric_Data *data);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const void *config, float damage, unsigned int flags, void *player, int strength, Moby *source, int sound);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ int IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return range * (rand() * (1.0f / 2147483648.0f)) + low;
}

static __inline__ void LerpVec3(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

void HighStakesGBClank_Update__FP4Mobyf(Moby *self, float dt)
{
    ClankState *state = self->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        int pick = RandomInt(4);

        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, D_L15_00298658[pick], 0.125f, 0, 1, 0.0f);
    }
    if (D_L15_00259810) {
        unsigned char near = IsNear(state->health, state->shownHealth);

        if (!near) {
            HUDBOSSBAR_Refresh__FUiffUc(0x7AB, state->maxHealth, state->health, 25);
        }
    }
    state->shownHealth = state->health;

    if (self->mode == 2) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            int i;

            self->mode = 0;
            for (i = 0; i < 10; i++) {
                Electric_Stop__FP13Electric_Data(state->electric[i]);
            }
            MOBY_StopSound__FUi(state->shockSound);
        } else if (self->timer <= 60.0f && self->timer >= 59.0f) {
            MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
                self, D_L15_00298620, 0.0f, 0, 0, 1, 0, 1);
        } else {
            float spread;
            int i;

            spread = 1.0f - (self->timer - 60.0f) / 75.0f;
            if (spread > 1.0f) {
                spread = 1.0f;
            }
            for (i = 0; i < 10; i++) {
                LerpVec3(&state->electricEnds[i], &D_L15_00298530[i], &D_L15_002985A8[i], RandomRange(0.0f, spread));
                Electric_Update__FP13Electric_Data(state->electric[i]);
            }
        }
    }
    if (self->mode == 4) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = 0;
        }
    }
    if (self->mode == 3) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = 0;
        }
    }
    if (self->mode == 1) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = 0;
        }
    }
}
