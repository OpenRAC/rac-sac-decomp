/* Begin__8CPCharge -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the charge: resets its data, blends to the charge animation and plays
 * the charge sound, whose handle is kept.
 */

typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;
    unsigned int id;
} SOUND_ASSET_HANDLE;

typedef struct ChargeData {
    float time;                 /* 0x00 */
    float trail;                /* 0x04 */
    int sound;                  /* 0x08 */
    unsigned char phase;        /* 0x0C */
    unsigned char unk_0D;
} ChargeData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    ChargeData *data;           /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern SOUND_ASSET_HANDLE D_L27_00340F68;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);

void Begin__8CPCharge(State *self)
{
    ChargeData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->phase = 0;
    data->time = 0.0f;
    data->trail = 0.0f;
    data->unk_0D = 1;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 1, 0, 0.1f);
    data->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L27_00340F68, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
