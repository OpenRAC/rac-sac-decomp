/* PostAnimCallback__18JackHenchbotLaunchP4Moby -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the launch loop plays, releases a henchbot from each hand in turn once the
 * animation has passed the time of that throw, unless eight of them are already active.
 * As in the retail code, the hand index is masked although it is already below two.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct ActorState {
    char pad_00[0x120];
    unsigned int anim;          /* 0x120 */
} ActorState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct LaunchSlot {
    void *moby;                 /* 0x00 */
    char pad_04[0x1C];
} LaunchSlot;

typedef struct JackParams {
    char pad_00[0x34];
    Moby *controller;           /* 0x34 */
} JackParams;

typedef struct ControllerParams {
    char pad_00[0x08];
    Moby *launcher;             /* 0x08 */
    struct Trigger *trigger;    /* 0x0C */
    Moby *target;               /* 0x10 */
} ControllerParams;

struct JackHenchbotLaunch;

extern float D_L11_002C5D60[2];
extern unsigned int D_L11_002C5D68[2];
extern float g_FudgeOffFloor;
extern float sqrtf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int arg);
extern Moby *HenchbotJack_Launch__FPC4VEC3T0(const VEC3 *pos, const VEC3 *direction);
extern void HenchbotJack_Setup__FP4MobyT0P7TriggerT0(Moby *moby, Moby *target, struct Trigger *trigger, Moby *launcher);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ unsigned int CountUsed(const LaunchSlot *slots)
{
    unsigned int used = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0)
            used++;
    }
    return used;
}

void PostAnimCallback__18JackHenchbotLaunchP4Moby(struct JackHenchbotLaunch *self, Moby *moby)
{
    if (((ActorState *)moby->state)->anim == 0x11) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            moby->phase = 0;
        if (moby->phase < 2) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= D_L11_002C5D60[moby->phase]) {
                MATRIX4 hand;
                VEC3 direction;
                ControllerParams *controller;
                Moby *launcher;

                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &hand, D_L11_002C5D68[moby->phase & 1], 1, 1);
                hand.pos.y += g_FudgeOffFloor;
                Scale(&direction, &hand.right, -1.0f / Length(&hand.right));
                controller = ((JackParams *)moby->params)->controller->params;
                launcher = controller->launcher;
                if (CountUsed(launcher->state) < 8) {
                    Moby *henchbot = HenchbotJack_Launch__FPC4VEC3T0((VEC3 *)&hand.pos, &direction);

                    if (henchbot != 0)
                        HenchbotJack_Setup__FP4MobyT0P7TriggerT0(henchbot, controller->target, controller->trigger, launcher);
                } else {
                    moby->timer = 0.0f;
                }
                moby->phase++;
            }
        }
    }
}
