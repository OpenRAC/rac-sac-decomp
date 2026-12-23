/* Update__25HenchbotGangMember_JumpInf -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the enemy fall with growing speed until it meets the ground, then plays
 * the landing animation and hands over to the next state.
 */

typedef struct VEC3 {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
} VEC3;


typedef struct JumpInData {
    float speed;                        /* 0x00 */
    float delay;                        /* 0x04 */
    unsigned char landed;               /* 0x08 */
} JumpInData;

typedef struct State {
    int unk_00;                         /* 0x00 */
    int unk_04;                         /* 0x04 */
    const void *vtable;                 /* 0x08 */
} State;

typedef struct GangMemberData {
    char pad_00[0x28];
    State nextState;                    /* 0x28 */
} GangMemberData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    GangMemberData *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpInData *data;                   /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct JumpIn {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
} JumpIn;

typedef struct CollSurfaceInfo {
    int unk_00[8];                      /* 0x00 */
} CollSurfaceInfo;

extern VEC3 G_UpVector;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *pos, float length, int mask, int flags);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

void Update__25HenchbotGangMember_JumpInf(JumpIn *self, float dt)
{
    JumpInData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    GangMemberData *state = moby->state;

    switch (data->landed) {
    case 0: {
        CollSurfaceInfo info;
        float distance;

        data->speed += 0.05f;
        if (data->speed > 0.4f) {
            data->speed = 0.4f;
        }
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &moby->pos, data->speed, 0x838, 0)) {
            AddScaled(&moby->pos, &G_UpVector, -distance);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
            data->landed = 1;
        } else {
            AddScaled(&moby->pos, &G_UpVector, -data->speed);
        }
        break;
    }
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            SetActiveState__12StateMachineP5State(self->machine, &state->nextState);
        }
        break;
    }
}
