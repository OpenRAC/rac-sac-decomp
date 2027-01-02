/* DamLeak_Update__FP4Mobyf -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one leak of the dam. A leak that is wide open draws its water and looks
 * for somebody to plug it; one that is closing stops its sounds and draws a
 * patch that grows as the water dries up.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct MobyType MobyType;

typedef struct LeakState {
    char pad_00[0x08];
    float strength;                         /* 0x08 */
    float health;                           /* 0x0C */
    float size;                             /* 0x10 */
    struct Moby *plugger;                   /* 0x14 */
    char pad_18[0x04];
    unsigned int sound;                     /* 0x1C */
    unsigned int loopSound;                 /* 0x20 */
} LeakState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    float field_2C;                         /* 0x2C */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    LeakState *state;                       /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0x0D];
    unsigned char leakCount;                /* 0x0D */
} SkillPointTempData;

typedef struct LeakMaterial {
    int texture;                            /* 0x00 */
} LeakMaterial;

extern SkillPointTempData g_skillPointTempData;
extern LeakMaterial D_L27_002B9BE4;
extern unsigned int G_invalidSoundHandle;

extern void DamLeak_UpdateWater__FP4Moby(Moby *self);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color);
extern Moby *CactusPirate_FindLeakTarget__FP4Moby(Moby *leak);
extern void CactusPirate_PlugLeak__FP4MobyT0(Moby *self, Moby *leak);
extern int CactusPirate_CanPlugLeak__FP4MobyT0(Moby *self, Moby *leak);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void StopSound(unsigned int *handle)
{
    if (SOUND_IsHandleValid__FUi(*handle)) {
        SOUND_StopPositionalSound__FUib(*handle, 0);
        *handle = G_invalidSoundHandle;
    }
}

void DamLeak_Update__FP4Mobyf(Moby *self, float dt)
{
    LeakState *state = self->state;
    unsigned int material;

    if (state->strength <= 0.0f && state->health <= 0.0f) {
        if (g_skillPointTempData.leakCount >= 1 && g_skillPointTempData.leakCount < 64) {
            g_skillPointTempData.leakCount = 128;
        }
        DamLeak_UpdateWater__FP4Moby(self);
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(14, D_L27_002B9BE4.texture, 0, 0, 1, 1, 0, 1, 0, 0);
        DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(&self->pos, &self->up, material, 2.0f, 2.0f, 0xFFFFFFFF);
        if (state->plugger == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 5.0f) {
                Moby *plugger = CactusPirate_FindLeakTarget__FP4Moby(self);

                if (plugger != 0) {
                    CactusPirate_PlugLeak__FP4MobyT0(plugger, self);
                    state->plugger = plugger;
                }
            }
        } else if (!CactusPirate_CanPlugLeak__FP4MobyT0(state->plugger, self)) {
            state->plugger = 0;
            self->timer = 0.0f;
        }
    } else if (state->strength < 1.0f) {
        StopSound(&state->sound);
        StopSound(&state->loopSound);
        state->plugger = 0;
        state->size += ((1.0f - state->strength) * 2.0f - state->size) * 0.1f;
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(14, D_L27_002B9BE4.texture, 0, 0, 1, 1, 0, 1, 0, 0);
        DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(&self->pos, &self->up, material, state->size, state->size, 0xFFFFFFFF);
    }
}
