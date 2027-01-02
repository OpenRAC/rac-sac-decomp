/* Mine_WaitGround__FP4Moby -- 312 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update of a mine lying on the ground: removes it when its time is up, and starts
 * the chase with a warning sound once a live target comes within its range.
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

typedef struct Moby Moby;

typedef struct {
    Moby *launcher;             /* 0x000 */
    Moby *target;               /* 0x004 */
    char pad_08[0x3C - 8];
    float unk_3C;               /* 0x03C */
    unsigned int level;         /* 0x040 */
    char pad_44[4];
    unsigned char hasMod22;     /* 0x048 */
    unsigned char hasMod23;     /* 0x049 */
    char pad_4A[0x1D0 - 0x4A];
    unsigned int sound;         /* 0x1D0 */
} MineState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    MineState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

extern const float D_L03_002D76D8[];
extern SOUND_ASSET_HANDLE D_L03_003DA698;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Mine_UpdateMinePosition_Ground__FP4Moby(Moby *self);
extern void Mine_UpdateWaitEffects__FP4Moby(Moby *self);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *center, float radius, int mask, int a3, int a4, int category, unsigned int flags);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void Mine_UpdateMeshGroup__FP4MobyUi(Moby *self, unsigned int mode);

void Mine_WaitGround__FP4Moby(Moby *self)
{
    MineState *state;
    Moby *target;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    state = self->state;
    Mine_UpdateMinePosition_Ground__FP4Moby(self);
    Mine_UpdateWaitEffects__FP4Moby(self);
    target = MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&self->pos, D_L03_002D76D8[state->level], 0x69, 1, 2, 1, 0);
    if (target != 0 && (target->flags & 0xE) == 0) {
        state->target = target;
        self->timer = 125.0f;
        self->mode = 3;
        state->unk_3C = 6.0f * (1.0f / 50.0f);
        MOBY_StopSound__FUi(state->sound);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA698, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        Mine_UpdateMeshGroup__FP4MobyUi(self, self->mode);
    }
}
