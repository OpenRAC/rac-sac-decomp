/* CLANK_Activate__FP6PLAYER -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts Clank in play: starts the level music, resets his states, animation and
 * position history, and sets the camera and enemy targeting up for him.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct Moby Moby;

typedef struct ClankParams {
    Moby *music;                    /* 0x00 */
} ClankParams;

typedef struct AnimNode {
    char pad_00[0xC5];
    unsigned char unk_C5;           /* 0xC5 */
} AnimNode;

typedef struct ANIM_Mixer {
    AnimNode *first;                /* 0x00 */
} ANIM_Mixer;

struct Moby {
    char pad_00[0x48];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[8];
    ClankParams *params;            /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
};

typedef struct PositionTrail {
    VEC3 points[3];                 /* 0x00 */
    int index;                      /* 0x24 */
    unsigned char count;            /* 0x28 */
} PositionTrail;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x40];
    int enemyTarget;                /* 0x2A4 */
    char pad_2A8[0x114];
    int unk_3BC;                     /* 0x3BC */
    char pad_3C0[0x1B0];
    int unk_570;                    /* 0x570 */
    char pad_574[0x540];
    StateMachine states;            /* 0xAB4 */
    char pad_AC8[0xC4];
    State idle;                     /* 0xB8C */
    char pad_BA0[0x1A0];
    StateMachine armStates;         /* 0xD40 */
    State armIdle;                  /* 0xD54 */
    char pad_D68[0x27C];
    PositionTrail trail;            /* 0xFE4 */
    char pad_1010[0x1B0];
    VEC4 lastPos;                   /* 0x11C0 */
    char pad_11D0[0x10];
    int unk_11E0;                   /* 0x11E0 */
} PLAYER;

extern void SOUND_SetGlobalFalloffScale__Ff(float scale);
extern void LevelMusic_Start__FP4Moby(Moby *music);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern int ENEMYTARGET_AddTarget__FP4Moby(Moby *moby);
extern void PLAYER_SetTarget__FP6PLAYERf(PLAYER *self, float height);

static __inline__ void CopyVec4(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

static __inline__ void CopyVec3(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static __inline__ void ZeroVec3(float *v)
{
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

static __inline__ void SetFirstNodeFlag(ANIM_Mixer *mixer, int on)
{
    if (mixer != 0 && mixer->first != 0)
        mixer->first->unk_C5 = on;
}

void CLANK_Activate__FP6PLAYER(PLAYER *self)
{
    unsigned int i;

    SOUND_SetGlobalFalloffScale__Ff(1.0f);
    if (self->moby->params->music != 0)
        LevelMusic_Start__FP4Moby(self->moby->params->music);

    SetActiveState__12StateMachineP5State(&self->states, &self->idle);
    SetActiveState__12StateMachineP5State(&self->armStates, &self->armIdle);
    self->unk_3BC = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.125f, 0, 1, 0.0f);

    CopyVec4(&self->lastPos.x, &self->pos.x);
    self->unk_11E0 = 0;
    self->moby->flags &= ~0x20;

    CopyVec3(&self->trail.points[0].x, &self->pos.x);
    for (i = 1; i < 3; i++)
        ZeroVec3(&self->trail.points[i].x);
    self->trail.index = 0;
    self->trail.count = 1;

    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(3.0f, 10, 1.0f, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.626f, 10, 1.0f, 2);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10, 1.0f, 2);

    self->enemyTarget = ENEMYTARGET_AddTarget__FP4Moby(self->moby);
    PLAYER_SetTarget__FP6PLAYERf(self, 0.3f);
    self->unk_570 = 0;
    SetFirstNodeFlag(self->moby->mixer, 1);
}
