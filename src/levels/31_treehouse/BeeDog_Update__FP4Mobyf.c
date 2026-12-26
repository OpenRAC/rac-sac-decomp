/* BeeDog_Update__FP4Mobyf -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the bee-spitting dog: it opens up while the player is inside its trigger,
 * turns towards the player and lets out a bee every other frame at the end of
 * the animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Trigger;
struct SpringParams;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int target;        /* 0x2A4 */
} PLAYER;

typedef struct MobySub {
    char pad_00[0x10];
    float animTime;             /* 0x10 */
} MobySub;

typedef struct BeeDogParams {
    struct Trigger *trigger;    /* 0x00 */
} BeeDogParams;

typedef struct BeeDogState {
    char pad_00[0x18];
    float turn;                 /* 0x18 */
    float turnSpeed;            /* 0x1C */
} BeeDogState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    char pad_46[2];
    MobySub *sub;               /* 0x48 */
    char pad_4C[8];
    BeeDogParams *params;       /* 0x54 */
    BeeDogState *state;         /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
extern const struct SpringParams D_L31_0024805C;
extern const VEC3 D_L31_002841B8;

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *matrix, float *angle, float *speed, unsigned int target, const struct SpringParams *spring);
extern void DogBee_Spawn__FPC4VEC3P7MATRIX4(const VEC3 *position, MATRIX4 *matrix);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], v->x);
    AddScaled(out, out, (const VEC3 *)&m->row[1], v->y);
    AddScaled(out, out, (const VEC3 *)&m->row[2], v->z);
}

void BeeDog_Update__FP4Mobyf(Moby *self, float dt)
{
    BeeDogState *state = self->state;
    VEC3 position;

    if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(self->params->trigger)) {
        if (self->mode == 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        if (MOBY_GetMobyAnim__FPC4Moby(self) != 5)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, 0.0f);
        self->mode = 0;
    }

    if (self->mode == 0)
        return;
    if (self->mode == 1) {
        GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&self->matrix, &state->turn, &state->turnSpeed,
                                                                 g_pActivePlayer->target, &D_L31_0024805C);
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 38.0f / 60.0f) {
            if (!(g_frameCount & 1)) {
                TransformPoint(&position, &self->matrix, &D_L31_002841B8);
                DogBee_Spawn__FPC4VEC3P7MATRIX4(&position, &self->matrix);
            }
            self->sub->animTime = 0.0f;
        }
    }
}
