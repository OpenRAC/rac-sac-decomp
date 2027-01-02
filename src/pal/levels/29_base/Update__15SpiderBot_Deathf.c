/* Update__15SpiderBot_Deathf -- 276 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the dead spider bot fall to the floor and, once it has landed and its
 * animation is over, blows it up with a sound and removes it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct BodyData {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    char pad_0E[0x72];
} BodyData;

typedef struct SpiderBotState {
    char pad_00[8];
    BodyData body;                  /* 0x08 */
    VEC3 velocity;                  /* 0x88 */
} SpiderBotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    SpiderBotState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_Death {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    unsigned char landed;           /* 0x10 */
    unsigned char animDone;         /* 0x11 */
} SpiderBot_Death;

extern SOUND_ASSET_HANDLE D_L29_003C4E00;

extern int GU_Fall__FP4VEC3fT0fii(void *pos, float height, VEC3 *velocity, float gravity, int mask, int flag);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const void *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int flag, float range, unsigned char channel, int loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void SetFlags(BodyData *body, int flags)
{
    body->flags |= flags;
}

static __inline__ void ClearFlags(BodyData *body, int flags)
{
    body->flags &= ~flags;
}

void Update__15SpiderBot_Deathf(SpiderBot_Death *self, float dt)
{
    Moby *moby = self->machine->moby;
    SpiderBotState *state = moby->state;

    SetFlags(&state->body, 8);
    if (!self->landed) {
        if (GU_Fall__FP4VEC3fT0fii(&moby->pos, 0.5f, &state->velocity, 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x38, 0)) {
            self->landed = 1;
        }
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        self->animDone = 1;
    }
    if (self->landed && self->animDone) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &moby->pos);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L29_003C4E00, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
    ClearFlags(&state->body, 8);
}
