/* Begin__17ClankAerialAttack -- 532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the attack: from high up Clank just falls, near the ground he jumps with the
 * speed and gravity that bring him to the right height in 18 frames. The rocket sound starts.
 * The field at 0x11BC of the player and the camera limit are set twice, as in the retail.
 */

struct Moby;

/* What the attack remembers from one frame to the next. */
typedef struct AerialAttackData {
    float rockets[6];           /* 0x00: particles due for each boot */
    int sound;                  /* 0x18 */
    float gravity;              /* 0x1C */
    float cameraSpeed;          /* 0x20 */
    float cameraHeight;         /* 0x24 */
    float cameraLimit;          /* 0x28 */
    int phase;                  /* 0x2C */
    unsigned char thrown;       /* 0x30 */
} AerialAttackData;

typedef struct State {
    char pad_00[4];
} State;

typedef struct FistMachine {
    char pad_00[0x14];
} FistMachine;

typedef struct CLANK {
    char pad_0000[0xB0];
    float fallSpeed;            /* 0x00B0 */
    char pad_00B4[0x184];
    float groundDistance;       /* 0x0238 */
    char pad_023C[0x24];
    struct Moby *moby;          /* 0x0260 */
    char pad_0264[0x158];
    int anim;                   /* 0x03BC */
    char pad_03C0[0x39C];
    float cameraHeight;         /* 0x075C */
    char pad_0760[0x5E0];
    FistMachine fists;          /* 0x0D40 */
    State fistIdle;             /* 0x0D54 */
    char pad_0D58[0x3BD];
    unsigned char unk_1115;     /* 0x1115 */
    char pad_1116[0xA6];
    int unk_11BC;               /* 0x11BC */
    char pad_11C0[0x31];
    unsigned char fallState;    /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0xC];
    AerialAttackData *data;     /* 0x0C */
    CLANK *clank;               /* 0x10 */
} StateMachine;

typedef struct ClankAerialAttack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} ClankAerialAttack;

typedef struct SOUND_ASSET_HANDLE {
    int unk_00;
    int unk_04;
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L01_003ACAA8;
extern void SetActiveState__12StateMachineP5State(FistMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(struct Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int follow);
extern void SmokeBomb_ClearDamagedEnemies__Fv(void);

/* Changes the animation, which starts at time 0. */
static __inline__ void PlayAnim(CLANK *clank, unsigned int anim, float blend)
{
    clank->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(clank->moby, anim, blend, 0, 1, 0.0f);
}

void Begin__17ClankAerialAttack(ClankAerialAttack *self)
{
    float limit = -0.2f;
    float frames = 18.0f;
    CLANK *clank = self->machine->clank;
    AerialAttackData *data = self->machine->data;
    float distance;

    SetActiveState__12StateMachineP5State(&clank->fists, &clank->fistIdle);
    clank->unk_11BC = 0;
    clank->unk_1115 = 1;
    data->cameraLimit = limit;
    distance = clank->groundDistance;
    if (distance > 0.8f) {
        data->phase = 0;
        data->gravity = 0.0093f;
    } else {
        clank->unk_11BC = 0;
        clank->fallSpeed = 0.0f;
        data->phase = 1;
        PlayAnim(clank, 0xA3, 0.15f);
        distance -= 0.6f;
        if (distance <= 0.2f) {
            float speed = 2.0f * (1.0f / 25.0f);
            float height = distance + speed * frames;

            data->cameraLimit = limit;
            if (height <= 0.0f) {
                float drop = -distance;

                speed = drop / frames * 1.1f;
                data->gravity = 2.0f * (speed * frames + distance) / (frames * frames);
            } else {
                data->gravity = 2.0f * height / (frames * frames);
            }
            clank->fallSpeed = speed;
        } else {
            data->gravity = 2.0f * distance / (frames * frames);
        }
    }
    data->cameraSpeed = 0.0f;
    data->cameraHeight = clank->cameraHeight;
    data->thrown = 0;
    data->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(clank->moby, &D_L01_003ACAA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    data->rockets[0] = 0.0f;
    data->rockets[1] = 0.0f;
    data->rockets[2] = 0.0f;
    data->rockets[3] = 0.0f;
    data->rockets[4] = 0.0f;
    data->rockets[5] = 0.0f;
    SmokeBomb_ClearDamagedEnemies__Fv();
    clank->fallState = 0;
}
