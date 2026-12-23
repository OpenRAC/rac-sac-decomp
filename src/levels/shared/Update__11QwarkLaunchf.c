/* Update__11QwarkLaunchf -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Qwark during a launch: switches from the take-off to the falling
 * animation, applies gravity and keeps the rising sound playing while he goes up.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0xAC - 0x3C];
    VEC3 velocity;              /* 0x0AC */
    char pad_0B8[0x164 - 0xB8];
    float turnGain;             /* 0x164 */
    char pad_168[0x260 - 0x168];
    Moby *moby;                 /* 0x260 */
    unsigned int flags;         /* 0x264 */
    char pad_268[0x3BC - 0x268];
    int anim;                   /* 0x3BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct QwarkLaunch {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    SOUND_ASSET_HANDLE sound;   /* 0x0C */
    unsigned int soundHandle;   /* 0x14 */
} QwarkLaunch;

extern unsigned int G_invalidSoundHandle;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char channel, int extra);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

static __inline__ void AddVector(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

void Update__11QwarkLaunchf(QwarkLaunch *self, float dt)
{
    PLAYER *player = self->machine->player;

    if (player->anim == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1) || player->velocity.y < 0.0f) {
            player->anim = 4;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 4, 0.15f, 0, 1, 0.0f);
        }
    }
    player->flags |= 0x20;
    player->turnGain = 1.0f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
    player->velocity.y -= 0.016f;
    if (player->velocity.y < -1.48f) {
        player->velocity.y = -1.48f;
    }
    AddVector(&player->pos, &player->velocity);
    if (player->velocity.y > 0.0f) {
        if (!SOUND_IsHandleValid__FUi(self->soundHandle)) {
            self->soundHandle = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, &self->sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
    } else {
        if (SOUND_IsHandleValid__FUi(self->soundHandle)) {
            SOUND_StopPositionalSound__FUib(self->soundHandle, 0);
            self->soundHandle = G_invalidSoundHandle;
        }
    }
}
