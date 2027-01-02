/* MineBouncer_Detonate__FP4Moby -- 300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Explodes a bouncing mine once it is at least a second old: sound, sparks,
 * damage around it according to its level, and removal of the object.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x4C];
    int level;                  /* 0x4C */
    unsigned int spawnFrame;    /* 0x50 */
} MineBouncerState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    MineBouncerState *state;    /* 0x58 */
} Moby;

extern unsigned int g_frameCount;
extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L03_003DA6F0;
extern const float D_L03_002D7748[];

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player, unsigned int gadget, int mask, int a7, int a8, const VEC3 *dir, unsigned char *hit);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void MineBouncer_Detonate__FP4Moby(Moby *self)
{
    MineBouncerState *state = self->state;
    float age = g_frameCount - state->spawnFrame;

    if (age < 25.0f) {
        return;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA6F0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &self->pos);
    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(&self->pos, D_L03_002D7748[state->level], state->level + 0x89, self, g_pActivePlayer, 9, 0x69, 1, 2, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
