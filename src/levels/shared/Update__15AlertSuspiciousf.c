/* Update__15AlertSuspiciousf -- 1072 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the search of a suspicious enemy: it walks to the suspected place, waits
 * for the look-around animation, and then wanders to random points nearby.
 *
 * The random direction is cleared as a whole before its x and z are set; the retail
 * code does the same.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct SquadSlot {
    char pad_00[8];
    float dirX;              /* 0x08 */
    float dirZ;              /* 0x0C */
    char pad_10[9];
    unsigned char active;    /* 0x19 */
    char pad_1A[6];
} SquadSlot; /* 0x20 bytes */

typedef struct SquadState {
    SquadSlot slots[1]; /* 0x00 */
} SquadState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;    /* 0x30 */
    char pad_3C[0x1C];
    void *state; /* 0x58 */
} Moby;

typedef struct Navigate {
    float x; /* 0x00 */
    float z; /* 0x04 */
} Navigate;

typedef struct AlertData {
    char pad_00[8];
    float x; /* 0x08 */
    float z; /* 0x0C */
} AlertData;

typedef struct AlertConfig {
    char pad_00[0x18];
    float searchRadius; /* 0x18 */
} AlertConfig;

typedef struct AlertInfo {
    AlertData *data;     /* 0x00 */
    AlertConfig *config; /* 0x04 */
    Moby *moby;          /* 0x08 */
} AlertInfo;

typedef struct SearchState {
    unsigned char mode; /* 0x00 */
} SearchState;

typedef struct StateMachine {
    char pad_00[0xC];
    SearchState *search; /* 0x0C */
    Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct SuspiciousConfig {
    unsigned int lookAnim;   /* 0x00 */
    unsigned int walkAnim;   /* 0x04 */
    char pad_08[4];
    const void *walkParams;  /* 0x0C */
    const void *runParams;   /* 0x10 */
} SuspiciousConfig;

typedef struct SquadMember {
    unsigned char index; /* 0x00 */
} SquadMember;

typedef struct AlertSuspicious {
    char pad_00[4];
    StateMachine *machine;    /* 0x04 */
    char pad_08[4];
    SuspiciousConfig *config; /* 0x0C */
    AlertInfo *alert;         /* 0x10 */
    Navigate *navigate;       /* 0x14 */
    Moby *squad;              /* 0x18 */
    SquadMember *member;      /* 0x1C */
    unsigned char detect;     /* 0x20 */
} AlertSuspicious;

extern float G_yClampDist;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *self, const AlertConfig *config, AlertData *data, const void *matrix, unsigned int level);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const void *params, unsigned int flags, float yClamp);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetTargetPos__15AlertSuspicious(AlertSuspicious *self);

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ float RandFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ void ScaleXZ(VEC3 *v, float s)
{
    v->x *= s;
    v->z *= s;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ float DistanceSquared(const Navigate *navigate, const Moby *moby)
{
    return Square(navigate->x - moby->pos.x) + Square(navigate->z - moby->pos.z);
}

void Update__15AlertSuspiciousf(AlertSuspicious *self, float dt)
{
    Moby *moby = self->machine->moby;
    SearchState *search = self->machine->search;

    if (self->detect) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(self->alert->moby, moby, self->alert->config, self->alert->data, moby, 2);
    }
    switch (search->mode) {
    case 0:
        if (Square(self->alert->data->x - self->navigate->x) + Square(self->alert->data->z - self->navigate->z) > Square(self->alert->config->searchRadius)) {
            SetTargetPos__15AlertSuspicious(self);
        }
        if (!Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->config->runParams, 0x40, G_yClampDist)
            || DistanceSquared(self->navigate, moby) <= 0.4f * 0.4f) {
            search->mode = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->lookAnim, 0.125f, 0, 1, 0.0f);
        }
        if (self->squad != 0 && self->member->index != 0xFF) {
            SquadState *squad = self->squad->state;

            if (squad->slots[self->member->index].active == 1) {
                search->mode = 1;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->lookAnim, 0.125f, 0, 1, 0.0f);
            }
        }
        MOBY_Moved__FP4Moby(moby);
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            VEC3 pos = { 0.0f, 0.0f, 0.0f };
            float angle = RandFloat() * 2.0f * 3.14159274f;

            pos.x = cosf(angle);
            pos.z = sinf(angle);
            ScaleXZ(&pos, self->alert->config->searchRadius);
            Add(&pos, &moby->pos);
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 0);
            search->mode = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->walkAnim, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 2:
        if (self->squad != 0 && self->member->index != 0xFF) {
            SquadState *squad = self->squad->state;
            SquadSlot *slot = &squad->slots[self->member->index];

            if (slot->active == 1) {
                VEC3 pos;

                pos.x = slot->dirX;
                pos.z = slot->dirZ;
                pos.y = 0.0f;
                Scale(&pos, self->alert->config->searchRadius);
                Add(&pos, &moby->pos);
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 0);
            }
        }
        if (!Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->config->walkParams, 0x40, G_yClampDist)
            || DistanceSquared(self->navigate, moby) <= 0.4f * 0.4f) {
            search->mode = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->lookAnim, 0.125f, 0, 1, 0.0f);
        }
        MOBY_Moved__FP4Moby(moby);
        break;
    }
}
