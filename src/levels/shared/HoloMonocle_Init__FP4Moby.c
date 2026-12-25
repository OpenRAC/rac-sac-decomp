/* HoloMonocle_Init__FP4Moby -- 772 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the monocle: camera angles, sounds, aim effect, the six scan lines
 * with random heights and speeds, the text boxes and the first-person view.
 * The aim effect's table is written twice, by the base constructor and by its own,
 * after a null test of its address, which always passes. The results of the bounding box
 * call and of the calls that forget the help messages are dropped.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct HoloMonocleAim {
    struct HoloMonocleAim *next;    /* 0x00 */
    struct HoloMonocleAim *previous; /* 0x04 */
    const void *vtable;             /* 0x08 */
    struct Moby *owner;             /* 0x0C */
    unsigned char savedFlag;        /* 0x10 */
} HoloMonocleAim;

typedef struct MonocleState {
    struct PLAYER *player;          /* 0x000 */
    float fov;                      /* 0x004 */
    float maxFov;                   /* 0x008 */
    struct Moby *target;            /* 0x00C */
    VEC3 targetPos;                 /* 0x010 */
    VEC3 weakPos[8];                /* 0x01C */
    unsigned char weakVisible[8];   /* 0x07C */
    char pad_084[0x1C];
    int unk_A0;                     /* 0x0A0 */
    unsigned int sound;             /* 0x0A4 */
    unsigned int zoomSound;         /* 0x0A8 */
    int lineTop[6];                 /* 0x0AC */
    float lineSpeed[6];             /* 0x0C4 */
    int unk_DC;                     /* 0x0DC */
    int unk_E0;                     /* 0x0E0 */
    unsigned int lastFrame;         /* 0x0E4 */
    int enemyIndex;                 /* 0x0E8 */
    unsigned int enemyVariant;      /* 0x0EC */
    HoloMonocleAim aim;             /* 0x0F0 */
    int lastCheckInfo;              /* 0x104 */
} MonocleState;

typedef struct Moby {
    char pad_00[0x58];
    MonocleState *state;            /* 0x58 */
} Moby;

typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

struct PLAYER;

extern struct PLAYER *g_pActivePlayer;
typedef struct FrameCounter {
    unsigned int count;             /* 0x00 */
} FrameCounter;

typedef struct SoundHandleRef {
    unsigned int handle;            /* 0x00 */
} SoundHandleRef;

extern FrameCounter g_frameCount;
extern SoundHandleRef G_invalidSoundHandle;
extern unsigned char g_moby_firstInit;
extern const char _vt$14EffectCallback[];
extern const char _vt$14HoloMonocleAim[];
extern const VEC3 D_L01_002AC4A8;
extern const VEC4 D_L01_002AC498;

extern int rand(void);
extern float CAMERA_GetFov__Fv(void);
extern void HoloMonocle_InitHUDTextBoxes__Fv(void);
extern void HoloMonocle_ResetDetailTextBox__FP4Mobyb(Moby *self, int full);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(struct PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ int RandomBetween(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ void ConstructEffectCallback(HoloMonocleAim *self)
{
    self->vtable = _vt$14EffectCallback;
    self->next = 0;
    self->previous = 0;
}

/* Constructs the aim effect in place. */
static __inline__ void ConstructAim(HoloMonocleAim *self)
{
    if (self != 0) {
        ConstructEffectCallback(self);
        self->vtable = _vt$14HoloMonocleAim;
    }
}

static __inline__ void ClearWeakPoints(MonocleState *state)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        state->weakVisible[i] = 0;
    }
}

int HoloMonocle_Init__FP4Moby(Moby *self)
{
    MonocleState *state = self->state;
    HUD_BoundingBox16 box;
    unsigned int i;

    state->player = g_pActivePlayer;
    state->maxFov = CAMERA_GetFov__Fv();
    state->fov = CAMERA_GetFov__Fv();
    state->enemyIndex = -1;
    state->lastCheckInfo = 6;
    state->enemyVariant = 0;
    state->target = 0;
    state->unk_DC = 0;
    state->unk_E0 = 0;
    state->unk_A0 = 0;
    state->lastFrame = g_frameCount.count;
    state->sound = G_invalidSoundHandle.handle;
    state->zoomSound = G_invalidSoundHandle.handle;
    ConstructAim(&state->aim);
    HoloMonocle_InitHUDTextBoxes__Fv();
    ClearWeakPoints(state);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3A, &box, 0.0f);
    for (i = 0; i < 6; i++) {
        int low = i * (1.0f / 6.0f) * GetHeight__17HUD_BoundingBox16(&box);
        int high = (i + 1) * (1.0f / 6.0f) * GetHeight__17HUD_BoundingBox16(&box);

        state->lineTop[i] = box.top + RandomBetween(low, high);
        state->lineSpeed[i] = RandomBelow(2) + 1;
    }
    if (g_moby_firstInit) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x17C);
        HUDHELP_ForgetHelpWasShown__Fi(-0x17D);
        HUDHELP_ForgetHelpWasShown__Fi(-0x17B);
        HUDHELP_ForgetHelpWasShown__Fi(-0x17A);
    }
    HoloMonocle_ResetDetailTextBox__FP4Mobyb(self, 1);
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(state->player, &D_L01_002AC4A8, (const VEC3 *)&D_L01_002AC498, 0.6f, 0.4f, 20.0f, 0);
    return 1;
}
