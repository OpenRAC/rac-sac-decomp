/* Level05UberDoorUnlockLogic_Update__FP4Mobyf -- 760 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for the door to become idle, then shows the access hint that fits the
 * door whenever the player stands in front of it, and keeps the player out of
 * the blocked area until the door is opened.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Trigger Trigger;

typedef struct {
    int hintCountdown;        /* 0x00 */
} UnlockLogicState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                 /* 0x30 */
    char pad_3C[9];
    unsigned char mode;       /* 0x45 */
    unsigned char phase;      /* 0x46 */
    char pad_47[0xD];
    void *params;             /* 0x54 */
    UnlockLogicState *state;  /* 0x58 */
} Moby;

typedef struct {
    int hintKind;             /* 0x00 */
    Moby *door;               /* 0x04 */
    Moby *lock;               /* 0x08 */
    Trigger *blockedArea;     /* 0x0C */
} UnlockLogicParams;

typedef struct {
    Trigger *trigger;         /* 0x00 */
} DoorParams;

typedef struct {
    char pad_00[8];
    Trigger *trigger;         /* 0x08 */
} LockParams;

typedef struct {
    Moby *moby;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const char D_L13_0029A6F8[];
extern const char D_L13_0029A710[];
extern const char D_L13_0029A730[];
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a3, int a4);
extern int rand(void);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void RepeatHint(UnlockLogicState *state, int id)
{
    if (HUDHELP_WasShown__Fi(id)) {
        if (state->hintCountdown == 0) {
            HUDHELP_ForgetHelpWasShown__Fi(id);
            state->hintCountdown = 2;
        } else {
            state->hintCountdown--;
        }
    }
}

void Level05UberDoorUnlockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    UnlockLogicParams *params = self->params;
    UnlockLogicState *state = self->state;
    Moby *lock = params->lock;
    VEC3 pos;
    const char *text;
    int id;

    switch (self->mode) {
    case 1:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(((LockParams *)lock->params)->trigger, &g_pActivePlayer.moby->pos)) {
            if (params->door->mode == 2) {
                if (HUDHELP_WasShown__Fi(-0xF1)) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0xF1);
                }
                HUDHELP_showHelp__FPCciUibT3(0, -0xF1, 0xFFFFFFFF, 0, 0);
                self->mode = 0;
            } else if (params->door->mode != 1) {
                if (lock->mode != 5
                    && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->blockedArea, &g_pActivePlayer.moby->pos)) {
                    CopyVec3(&pos, &g_pActivePlayer.moby->pos);
                    TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->blockedArea, &pos.x, &pos.z);
                    PLAYER_SetPosition__FPC4VEC3(&pos);
                } else if (self->phase == 0
                    && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(((DoorParams *)params->door->params)->trigger, &g_pActivePlayer.moby->pos)) {
                    if (params->hintKind == 0) {
                        RepeatHint(state, -0xF0);
                        HUDHELP_showHelp__FPCciUibT3(D_L13_0029A6F8, -0xF0, 75, 0, 0);
                    } else if (params->hintKind == 1) {
                        RepeatHint(state, -0xEF);
                        HUDHELP_showHelp__FPCciUibT3(0, -0xEF, 0xFFFFFFFF, 0, 0);
                    } else if (params->hintKind == 2) {
                        if (rand() * (1.0f / 2147483648.0f) <= 0.5f) {
                            text = D_L13_0029A710;
                            id = -0xED;
                        } else {
                            text = D_L13_0029A730;
                            id = -0xEE;
                        }
                        RepeatHint(state, id);
                        HUDHELP_showHelp__FPCciUibT3(text, id, 75, 0, 0);
                    }
                    self->phase = 1;
                }
            }
        } else if (self->phase == 1) {
            self->phase = 0;
        }
        break;
    case 0:
        if (params->door->mode == 0) {
            self->mode = 1;
        }
        break;
    }
}
