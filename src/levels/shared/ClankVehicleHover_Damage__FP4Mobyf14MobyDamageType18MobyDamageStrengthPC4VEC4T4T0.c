/* ClankVehicleHover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to Clank's hover vehicle: explodes it when the player's health
 * runs out, otherwise plays the hit animation and sound for the damage type.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct SoundHandle {
    int unk_00;
    int unk_04;
} SoundHandle;

typedef struct HoverState {
    char pad_00[0x74];
    unsigned int flags;         /* 0x74 */
    char pad_78[0x7C];
    int mode;                   /* 0xF4 */
    char pad_F8[0xE0];
    int invulnerableTime;       /* 0x1D8 */
} HoverState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    HoverState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;               /* 0x274 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern SoundHandle g_rssSoundHandle[];
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *moby, int anim, float blend);
extern void ClankVehicle_GetHitFlavor__Fv(void);

static __inline__ void PlayRssSound(Moby *moby, int sound)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &g_rssSoundHandle[sound], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

int ClankVehicleHover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    HoverState *state = self->state;
    PLAYER *player;

    if (state->mode == 6 || state->mode == 7 || state->invulnerableTime > 0 || (state->flags & 2))
        return 1;
    player = g_pActivePlayer;
    player->health -= damage;
    if (player->health <= 0.0f) {
        GLOBALVARS_CountPlayerDeath__Fv();
        player->health = 0.0f;
        self->flags |= 8;
        state->flags |= 2;
        self->flags |= 0x20;
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &self->pos);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui((const MATRIX4 *)self, 0x6AC859CB);
        PlayRssSound(self, 3);
        return 3;
    }
    if (type != 2) {
        ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(self, 6, 0.1f);
        PlayRssSound(self, 5);
        ClankVehicle_GetHitFlavor__Fv();
    } else {
        state->flags |= 1;
        ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(self, 7, 0.1f);
        PlayRssSound(self, 5);
    }
    return 2;
}
