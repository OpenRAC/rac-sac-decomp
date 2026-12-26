/* PostAnimCallback__17ChuuninFireBreathP4Moby -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breathes fire from the chuunin's mouth once its bones are placed: a small
 * flame while it draws breath, then the full jet, which burns the player it hits.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct CollPrims {
    unsigned char count;              /* +0x00 */
    const void *prims;                /* +0x04 */
} CollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    CollPrims *collision;             /* +0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* +0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                   /* +0x00 */
    MobyType *type;                   /* +0x40 */
    unsigned char form;               /* +0x44 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                       /* +0x260 */
} PLAYER;

typedef struct FireBreathData {
    float length;                     /* +0x00 */
    float charge;                     /* +0x04 */
    char pad_08[8];
    unsigned char charging;           /* +0x10 */
} FireBreathData;

typedef struct StateMachine {
    char pad_00[0xC];
    FireBreathData *data;             /* +0x0C */
} StateMachine;

typedef struct ChuuninFireBreath {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
} ChuuninFireBreath;

typedef struct FireSmokeConfig {
    float minSize;                    /* +0x00 */
    float maxSize;                    /* +0x04 */
    int unk_08[12];                   /* +0x08 */
} FireSmokeConfig;

typedef struct FIRESMOKE_CylinderEmitter {
    VEC3 start;                       /* +0x00 */
    VEC3 end;                         /* +0x0C */
    float radius;                     /* +0x18 */
    const FireSmokeConfig *config;    /* +0x1C */
    const void *unk_20;               /* +0x20 */
} FIRESMOKE_CylinderEmitter;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern int D_L04_00288EAC;
extern const FireSmokeConfig D_L04_00288EF0;
extern const char D_L04_00288F28[];
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff(int system, const FIRESMOKE_CylinderEmitter *emitter, int count, float a, float b);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *start, const VEC4 *dir, float length, const void *prims, int count, const MATRIX4 *matrix);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ unsigned char IsZero(float value)
{
    if (!(__builtin_fabsf(value) <= 0.00001f))
        return 0;
    return 1;
}

static __inline__ int HitsMoby(const VEC3 *start, const VEC4 *dir, float length, const Moby *moby)
{
    const CollPrims *coll = moby->type->forms[moby->form].collision;

    return MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(start, dir, length, coll->prims, coll->count, &moby->matrix);
}

void PostAnimCallback__17ChuuninFireBreathP4Moby(ChuuninFireBreath *self, Moby *moby)
{
    FireBreathData *data = self->machine->data;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 3) {
        FIRESMOKE_CylinderEmitter emitter;
        MATRIX4 mouth;
        float length;
        const VEC4 *dir = &mouth.right;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &mouth, 4, 1, 0);
        emitter.start.x = mouth.pos.x + mouth.right.x * 0.3f;
        emitter.start.y = mouth.pos.y + mouth.right.y * 0.3f;
        emitter.start.z = mouth.pos.z + mouth.right.z * 0.3f;
        emitter.radius = 0.1f;
        emitter.unk_20 = D_L04_00288F28;
        if (data->charging) {
            FireSmokeConfig config = D_L04_00288EF0;

            emitter.config = &config;
            config.minSize = config.maxSize = data->charge * 0.09f + 0.01f;
            AddScaled(&emitter.end, &emitter.start, &moby->matrix.forward, 0.1f);
            FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff(D_L04_00288EAC, &emitter, 20, 0.0f, 0.0f);
        }
        length = data->length;
        if (!IsZero(length)) {
            AddScaled(&emitter.end, &emitter.start, &moby->matrix.forward, length);
            emitter.config = &D_L04_00288EF0;
            FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff(D_L04_00288EAC, &emitter, 20, 0.0f, 0.0f);
            if ((unsigned char)HitsMoby(&emitter.start, dir, data->length, g_pActivePlayer->moby)) {
                PLAYER *player = g_pActivePlayer;
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xCD7FBFA1, 0x97FAF80E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int type = ENEMYSTATS_GetAttackType__FUiUiUib(0xCD7FBFA1, 0x97FAF80E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0xCD7FBFA1, 0x97FAF80E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, damage, type, strength, &mouth.pos, dir, moby, 0);
            }
        }
    }
}
