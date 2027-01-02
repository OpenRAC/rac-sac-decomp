/* HighStakesGBClank_Damage__FP4MobyUif -- 804 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes health from Clank in the giant robot arena and, when he is not already
 * reacting to a hit, starts the reaction that belongs to the damage type.
 * An unlisted type picks one of the known reactions at random.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct ClankState {
    void *effects;                 /* 0x00 */
    float health;                  /* 0x04 */
    char pad_08[8];
    void *electric[10];            /* 0x10 */
    VEC3 electricEnds[10];         /* 0x38 */
    unsigned int shockSound;       /* 0xB0 */
} ClankState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                      /* 0x30 */
    char pad_3C[9];
    unsigned char mode;            /* 0x45 */
    char pad_46[0x12];
    ClankState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                   /* 0x70 */
} Moby;

extern unsigned int D_L15_00298668[];
extern char g_HSClank_IceConfig[];
extern SOUND_ASSET_HANDLE D_L15_003977B0;
extern SOUND_ASSET_HANDLE D_L15_003977B8;
extern char D_L15_00298640[];
extern char G_mobyFlameDefaultEffect[];
extern char D_L15_00259820[];
extern VEC3 D_L15_002984B8[];
extern VEC3 D_L15_00298530[];
extern const VEC3 G_UpVector;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void IceShards_Spawn__FP4MobyPC15IceShardsConfig(Moby *moby, const void *config);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int d);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const void *config, float damage, unsigned int flags, void *player, int strength, int sound, const void *effect, const VEC3 *offset);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(void *data, const void *config, const VEC3 *start, const VEC3 *end, const VEC3 *up);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void HighStakesGBClank_Damage__FP4MobyUif(Moby *self, unsigned int damage, float strength)
{
    ClankState *state = self->state;
    int pick;
    int i;

    state->health -= strength;
    if (self->mode == 0) {
        pick = RandomInt(3);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, D_L15_00298668[pick], 0.125f, 0, 1, 0.0f);
        switch (damage) {
        case 6:
            self->mode = 3;
            IceShards_Spawn__FP4MobyPC15IceShardsConfig(self, g_HSClank_IceConfig);
            self->timer = 100.0f;
            break;
        case 2:
        case 11:
            self->mode = 4;
            self->timer = 12.0f;
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, &self->pos);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L15_003977B0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            break;
        case 3:
            self->mode = 1;
            self->timer = 75.0f;
            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                self, D_L15_00298640, 0.0f, 0, 0, 0, 1, G_mobyFlameDefaultEffect, 0);
            break;
        case 13:
            self->mode = 2;
            self->timer = 75.0f;
            state->shockSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L15_003977B8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            for (i = 0; i < 10; i++) {
                CopyVec3(&state->electricEnds[i], &D_L15_00298530[i]);
                Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                    state->electric[i], D_L15_00259820, &D_L15_002984B8[i], &state->electricEnds[i], &G_UpVector);
            }
            break;
        default:
            switch (RandomInt(5)) {
            case 0:
                HighStakesGBClank_Damage__FP4MobyUif(self, 6, strength);
                break;
            case 1:
                HighStakesGBClank_Damage__FP4MobyUif(self, 2, strength);
                break;
            case 2:
                HighStakesGBClank_Damage__FP4MobyUif(self, 11, strength);
                break;
            case 3:
                HighStakesGBClank_Damage__FP4MobyUif(self, 3, strength);
                break;
            case 4:
                HighStakesGBClank_Damage__FP4MobyUif(self, 13, strength);
                break;
            }
            break;
        }
    }
}
