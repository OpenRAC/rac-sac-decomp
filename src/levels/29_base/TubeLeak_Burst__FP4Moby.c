/* TubeLeak_Burst__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts the leaking tube: a player inside the tube's trigger is lifted and the
 * alarm starts to sound, otherwise the linked tubes and the leak itself are
 * removed.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct Moby;

typedef struct TubeLeakParams {
    char pad_00[0x8];
    struct Moby *tubes[3];      /* 0x08 */
    void *trigger;              /* 0x14 */
} TubeLeakParams;

typedef struct TubeLeakState {
    char pad_00[0x18];
    unsigned int alarmSound;    /* 0x18 */
    unsigned int burstSound;    /* 0x1C */
} TubeLeakState;

typedef struct Moby {
    char pad_00[0x54];
    TubeLeakParams *params;     /* 0x54 */
    TubeLeakState *state;       /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                 /* 0x260 */
    int flags;                  /* 0x264 */
    char pad_268[0xAA4];
    unsigned char unk_D0C;      /* 0xD0C */
} PLAYER;

typedef struct PlayerHolder { PLAYER *p; } PlayerHolder;

extern PlayerHolder g_pActivePlayer;
extern unsigned char D_L29_0027F898;
extern SOUND_ASSET_HANDLE D_L29_003C4F90;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void TubeLeak_Burst__FP4Moby(Moby *self)
{
    TubeLeakParams *params = self->params;
    TubeLeakState *state = self->state;
    unsigned int i;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.p->pos)) {
        PLAYER *player;

        D_L29_0027F898 = 1;
        player = g_pActivePlayer.p;
        player->unk_D0C = 1;
        player->flags &= ~0x400;
        player->pos.y += 0.1f;
        state->burstSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(g_pActivePlayer.p->moby, &D_L29_003C4F90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    } else {
        for (i = 0; i < 3; i++) {
            if (params->tubes[i] != 0) {
                MOBY_DestroyMoby__FP4MobybN21(params->tubes[i], 1, 1, 1);
            }
        }
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
