/* ZillaBotNinja_Explode__FP4Moby -- 508 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows up a robot ninja: plays the one-time hint, emits the blast, stops its chase, counts it for the skill point
 * and destroys it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int word_00, word_04; } SoundHandle;

typedef struct NinjaState {
    char pad_00[0x78];
    unsigned char chaseSlot;    /* 0x78 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    void *state;                /* 0x58 */
} Moby;

typedef struct ChaseSlot {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} ChaseSlot;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ChaseSlot *slots;           /* 0x58 */
} ControllerMoby;

typedef struct BLAST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    float innerRadius;          /* 0x0C */
    float outerRadius;          /* 0x10 */
    float field_14;
    float field_18;
    const void *emitConfig;     /* 0x1C */
    const void *groupConfig;    /* 0x20 */
} BLAST_SphereEmitter;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char ninjaKills;   /* 0x08 */
    char pad_09[3];
    unsigned char field_0C;     /* 0x0C */
} SkillPointTempData;

extern const char D_L05_00237C38[];
extern const char g_zbn_blast_emit_config[];
extern const char g_zbn_blast_group_config[];
extern int D_L05_00203874;
extern ControllerMoby *D_L05_0020386C;
extern const SoundHandle D_L05_00336CA8;
extern SkillPointTempData g_skillPointTempData;

extern int HUDHELP_IsHelpShowing__Fv(void);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_WasShown__Fi(int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(int system, const BLAST_SphereEmitter *emitter, int count, float time, float timeStep);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, unsigned int slot);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ const ChaseSlot *GetSlot(const ControllerMoby *controller, unsigned int slot) { return &controller->slots[slot]; }
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

void ZillaBotNinja_Explode__FP4Moby(Moby *moby)
{
    NinjaState *state = moby->state;
    VEC3 pos;

    if (!HUDHELP_IsHelpShowing__Fv() && !LevelMusic_IsVOPlayingOrQueued__Fv())
        HUDHELP_showHelp__FPCciUibT3(D_L05_00237C38, -0x1BC, 0xFFFFFFFF, 0, 0);

    Vec3Copy(&pos, &moby->pos);
    pos.y += 3.0f;
    if (HUDHELP_WasShown__Fi(-0x1BC)) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(13, &pos);
    } else {
        BLAST_SphereEmitter emitter;

        Vec3Copy(&emitter.pos, &pos);
        emitter.emitConfig = g_zbn_blast_emit_config;
        emitter.innerRadius = 2.0f;
        emitter.outerRadius = 3.0f;
        emitter.groupConfig = g_zbn_blast_group_config;
        emitter.field_18 = emitter.field_14 = 1.0f;
        BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(D_L05_00203874, &emitter, 10, 0.0f, 0.0f);
    }

    if (GetSlot(D_L05_0020386C, state->chaseSlot)->flags & 1)
        EnemyController_StopChase__FP4MobyUi(D_L05_0020386C, state->chaseSlot);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L05_00336CA8, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);

    if (!GLOBAL_GetFlagBit__FUiUc(25, 3)) {
        if (++g_skillPointTempData.ninjaKills >= 99) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(25, 0xFF, 3);
            g_skillPointTempData.field_0C = 0x40;
        }
    }
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
