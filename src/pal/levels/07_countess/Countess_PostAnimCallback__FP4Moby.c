/* Countess_PostAnimCallback__FP4Moby -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drips from three bones and fades the Countess out after she appears, then
 * applies the movement of her animation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active; /* 0x60 */
    char pad_61[7];
} AnimTranslator;

typedef struct CountessState {
    int effects;               /* 0x00 */
    AnimTranslator translator; /* 0x04 */
    MATRIX4 matrix;            /* 0x6C */
    int matchedAnim;           /* 0xAC */
    int jointsAnim;            /* 0xB0 */
    int pendingAnim;           /* 0xB4 */
    VEC3 direction;            /* 0xB8 */
    float fadeTime;            /* 0xC4 */
    unsigned char unk_C8;      /* 0xC8 */
} CountessState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    CountessState *state; /* 0x58 */
    char pad_5C[0x74 - 0x5C];
    unsigned short drawFlags; /* 0x74 */
    char pad_76[3];
    unsigned char fade; /* 0x79 */
} Moby;

typedef struct DripRange {
    unsigned char bytes[8];
} DripRange;

typedef struct DripEmitter {
    VEC3 pos;        /* 0x00 */
    DripRange range; /* 0x0C */
    float floorY;    /* 0x14 */
} DripEmitter;

extern unsigned int g_frameCount;
extern int D_L07_002989A0[3];
extern DripRange D_L07_002989B0;
extern char D_L07_002989B8[];
extern int D_L07_0025AF60;
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out,
    unsigned int bone, int arg3, int arg4);
extern void Drip_Emit__FP11DripEmitterPC10DripConfigUii(DripEmitter *emitter, const void *config,
    unsigned int count, int arg3);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(AnimTranslator *translator,
    Moby *moby, MATRIX4 *matrix);
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

void Countess_PostAnimCallback__FP4Moby(Moby *moby)
{
    CountessState *state = moby->state;

    PostAnimCallback__21EffectCallbackManagerP4Moby(state, moby);

    if (!(moby->drawFlags & 8)) {
        state->fadeTime += 1.0f / 25.0f;
        if (state->fadeTime <= 3.3f) {
            unsigned int i;

            for (i = 0; i < 3; i++) {
                if ((g_frameCount & 7) == i) {
                    DripEmitter emitter;

                    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &emitter.pos,
                        D_L07_002989A0[i], 1, 0);
                    emitter.range = D_L07_002989B0;
                    emitter.floorY = moby->pos.y;
                    Drip_Emit__FP11DripEmitterPC10DripConfigUii(&emitter, D_L07_002989B8, 1,
                        D_L07_0025AF60);
                }
            }
        }
        if (!(g_frameCount & 1)) {
            moby->fade++;
        }
        if (state->fadeTime >= 5.0f) {
            moby->drawFlags |= 8;
        }
    }

    if (MOBY_GetMobyAnim__FPC4Moby(moby) != 0x1B) {
        AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(&state->translator, moby,
            &state->matrix);
        if (state->translator.active == 3) {
            Add(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&state->translator));
        }
    }
}
