/* Begin__11QwarkLaunch -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the launch: plays the jump animation, restores the movement spring and
 * looks up the launch sound.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SPRING_V4 {
    VEC4 value;                             /* 0x00 */
    VEC4 target;                            /* 0x10 */
    VEC4 velocity;                          /* 0x20 */
    float unk_30[3];                        /* 0x30 */
} SPRING_V4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Qwark {
    char pad_000[0xBC];
    SPRING_V4 moveSpring;                   /* 0xBC */
    SPRING_V4 savedSpring;                  /* 0xF8 */
    char pad_134[0x260 - 0x134];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x3BC - 0x264];
    int moveAnim;                           /* 0x3BC */
    char pad_3C0[0xAB4 - 0x3C0];
    float lift;                             /* 0xAB4 */
} Qwark;

typedef struct StateMachine {
    char pad_00[0x10];
    Qwark *owner;                           /* 0x10 */
} StateMachine;

typedef struct QwarkLaunch {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    SOUND_ASSET_HANDLE launchSound;         /* 0x0C */
    int soundHandle;                        /* 0x14 */
} QwarkLaunch;

extern int G_invalidSoundHandle;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ void PlayAnim(Moby *moby, unsigned int anim, float blend)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

void Begin__11QwarkLaunch(QwarkLaunch *self)
{
    Qwark *owner = self->machine->owner;

    owner->moveAnim = 3;
    PlayAnim(owner->moby, 3, 0.15f);
    owner->lift = 0.0f;
    GU_CopySpring_V4__FP9SPRING_V4T0b(&owner->moveSpring, &owner->savedSpring, 0);
    LoadSound(&self->launchSound, 0x6DBE0EA3, 0xC5C2DCE1);
    self->soundHandle = G_invalidSoundHandle;
}
