/* Klunk_PostAnimCallback__FP4Moby -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the animation of Klunk: updates his states and effects, throws sparks where a
 * blow of his lands and draws the glow of his antenna.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct StateMachine {
    char pad_00[0x18];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                             /* 0x00 */
} EffectCallbackManager;

typedef struct SPARK_SphereSectionEmitter {
    VEC3 pos;                               /* 0x00 */
} SPARK_SphereSectionEmitter;

typedef struct KlunkState {
    char pad_00[0x68];
    StateMachine machine;                   /* 0x68 */
    char pad_80[0x20];
    EffectCallbackManager effects;          /* 0xA0 */
    char pad_A4;
    unsigned char emitSparks;               /* 0xA5 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x58];
    KlunkState *state;                      /* 0x58 */
} Moby;

extern SPARK_SphereSectionEmitter D_L30_0025D8E8;
extern int D_L30_0025D8B8;
extern unsigned int g_antennaGlowMat;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *manager, Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(int system, const SPARK_SphereSectionEmitter *emitter,
    int count, float a, float b);
extern void DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, int unused, float angle);

void Klunk_PostAnimCallback__FP4Moby(Moby *self)
{
    KlunkState *state = self->state;
    VEC3 pos;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    if (state->emitSparks) {
        state->emitSparks = 0;
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 124) {
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &D_L30_0025D8E8.pos, 13, 1, 0);
            EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(D_L30_0025D8B8, &D_L30_0025D8E8, 10, 0.0f, 0.0f);
        } else if (MOBY_GetMobyAnim__FPC4Moby(self) == 123) {
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &D_L30_0025D8E8.pos, 39, 1, 0);
            EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(D_L30_0025D8B8, &D_L30_0025D8E8, 10, 0.0f, 0.0f);
        }
    }
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 11, 1, 0);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, g_antennaGlowMat, 0.1f, 0.1f, 0xAA0000FF, 0, 0.05f);
}
