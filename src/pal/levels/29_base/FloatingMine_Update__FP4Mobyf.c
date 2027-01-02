/* FloatingMine_Update__FP4Mobyf -- 580 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows the mine up once it has been set off. Until then the mine flashes, hums
 * and drifts towards a player who is close and inside its trigger.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FloatingMineState {
    char pad_00[0x20];
    unsigned int sound;             /* 0x20 */
} FloatingMineState;

typedef struct FloatingMineParams {
    char pad_00[0x10];
    void *trigger;                  /* 0x10 */
} FloatingMineParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    FloatingMineParams *params;     /* 0x54 */
    FloatingMineState *state;       /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L29_003C1218;
extern SOUND_ASSET_HANDLE D_L29_003C1220;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float scale);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
                                                                 float volume, float pitch, int follow,
                                                                 float distance, unsigned char priority, int flag);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int effect, const VEC3 *pos);
extern void CAMSHAKE_RadialImpulse__FPC4VEC3fffff(const VEC3 *pos, float inner, float outer, float strength,
                                                 float frequency, float decay);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const VEC3 *pos, VEC2 *direction);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(Moby *moby, unsigned int color, int speed, int loop);
extern void FloatingMine_PushAndDamagePlayer__FP4Moby(Moby *self);
extern void FloatingMine_CheckCollisions__FP4Moby(Moby *self);

static __inline__ void StopSound(FloatingMineState *state)
{
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        MOBY_StopSound__FUi(state->sound);
        state->sound = G_invalidSoundHandle;
    }
}

static __inline__ float Min(float a, float b)
{
    return a < b ? a : b;
}

/* Moves a point along a direction on the ground. */
static __inline__ void Move(VEC3 *pos, const VEC2 *direction, float distance)
{
    pos->x += direction->x * distance;
    pos->z += direction->y * distance;
}

void FloatingMine_Update__FP4Mobyf(Moby *self, float dt)
{
    FloatingMineParams *params = self->params;
    FloatingMineState *state = self->state;
    VEC2 direction;
    float distance;

    if (self->mode == 1) {
        StopSound(state);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C1220, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x27, &self->pos);
        CAMSHAKE_RadialImpulse__FPC4VEC3fffff(&self->pos, 64.0f, 225.0f, 100.0f, 12.0f, 15.0f);
        FloatingMine_PushAndDamagePlayer__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &self->pos, &direction);
    if (distance < 16.0f && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_SetPitchScale__FUif(state->sound, Min(4.0f / distance, 3.0f));
        } else {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C1218, 1.0f, 1.0f, 1,
                                                                                1.0f, 0, 0);
        }
        MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(self, 0xFF0000FF, 0, 1);
        FloatingMine_CheckCollisions__FP4Moby(self);
        Move(&self->pos, &direction, 1.0f / 50.0f);
    } else {
        StopSound(state);
    }
}
