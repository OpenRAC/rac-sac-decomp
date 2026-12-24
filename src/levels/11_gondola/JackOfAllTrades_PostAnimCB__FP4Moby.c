/* JackOfAllTrades_PostAnimCB__FP4Moby -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation callbacks of the active state and of the effects. In the laser phase
 * it also fires a bolt from alternating bones, with a little random spread.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[0x14];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[0x2C];
    struct JackData *state;         /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    char pad_00[0x28];
} EffectCallbackManager;

typedef struct JackData {
    char pad_00[0x54];
    EffectCallbackManager effects;  /* 0x54 */
    char pad_7C[0x90];
    StateMachine machine;           /* 0x10C */
    char pad_120[0x70];
    unsigned char laserPhase;       /* 0x190 */
} JackData;

typedef struct LASERBOLT_Troupe {
    char pad_00[0x10];
} LASERBOLT_Troupe;

extern unsigned int g_frameCount;
extern float g_FudgeOffFloor;
extern int D_L11_002C5BD8[2];
extern LASERBOLT_Troupe D_L11_003CC030;
extern int rand(void);
extern float sqrtf(float x);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *receiver, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *object);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(LASERBOLT_Troupe *troupe, const VEC3 *pos, const VEC3 *direction, unsigned int flags);

static __inline__ float RandomRange(float low, float high)
{
    return rand() * (1.0f / 2147483648.0f) * (high - low) + low;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-7f) {
        Copy(out, fallback);
    } else {
        Scale(out, v, 1.0f / sqrtf(square));
    }
}

void JackOfAllTrades_PostAnimCB__FP4Moby(Moby *self)
{
    JackData *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    if (state->laserPhase == 2) {
        VEC3 pos;
        VEC3 direction;
        float side;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, D_L11_002C5BD8[g_frameCount & 1], 1, 1);
        pos.y += g_FudgeOffFloor;
        Copy(&direction, &self->forward);
        direction.y += RandomRange(-0.5f, 0.5f);
        side = RandomRange(-1.0f, 1.0f);
        direction.x += self->right.x * side;
        direction.z += self->right.z * side;
        Normalize(&direction, &direction, &self->forward);
        LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(&D_L11_003CC030, &pos, &direction, 0);
    }
}
