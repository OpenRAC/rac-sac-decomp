/* PostMotionUpdate__13GCP_WalkStateP16GiantClankPlayer -- 736 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Picks the walk animation (forward, backward, left or right) from the angle between
 * the movement and the facing direction, plays a short turn between a side step and
 * the forward walk, and waits a few frames between two changes.
 * A change that is not one of the two turns tests again whether the new animation is the
 * forward walk and whether the current one is a turn.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct State {
    int unk_00[3];
} State;

typedef struct StateMachine {
    State *first;       /* 0x00 */
    State *current;     /* 0x04 */
    int unk_08[3];
} StateMachine;

typedef struct Moby Moby;

typedef struct AnimState {
    char pad_00[0x90];
    float time;             /* 0x90 */
} AnimState;

struct Moby {
    char pad_00[0x48];
    AnimState *animState;   /* 0x48 */
};

typedef struct GiantClankPlayer {
    char pad_000[0x20];
    VEC3 facing;                    /* 0x020 */
    char pad_02C[0x80];
    VEC3 velocity;                  /* 0x0AC */
    char pad_0B8[0x1A8];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x958];
    int anim;                       /* 0xBBC */
    char pad_BC0[0x8];
    StateMachine machine;           /* 0xBC8 */
    char pad_BDC[0xC];
    State stateArmed;               /* 0xBE8 */
} GiantClankPlayer;

typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct WalkState {
    int unk_00;
    unsigned char entered;  /* 0x04 */
    int delay;              /* 0x08 */
} WalkState;

typedef struct AnimInfo {
    int unk_00[3];
    unsigned char keepsTime;    /* 0x0C */
} AnimInfo;

extern AnimInfo D_L05_00238370[];
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float GCP_AnimGetTime__FP16GiantClankPlayer(GiantClankPlayer *player);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern float sqrtf(float x);

static __inline__ void GetHeading(VEC2 *out, const VEC3 *velocity, const VEC3 *facing)
{
    float speedSquared = velocity->x * velocity->x + velocity->z * velocity->z;

    if (speedSquared < 9.53674316e-07f) {
        out->x = facing->x;
        out->y = facing->z;
    } else {
        float speed = sqrtf(speedSquared);
        float scale = 1.0f / speed;

        out->x = scale * velocity->x;
        out->y = scale * velocity->z;
    }
}

static __inline__ float Along(const VEC2 *heading, const VEC3 *direction)
{
    return heading->x * direction->x + heading->y * direction->z;
}

static __inline__ float Across(const VEC2 *heading, const VEC3 *direction)
{
    return heading->y * direction->x - heading->x * direction->z;
}

static __inline__ unsigned char IsNotForward(int anim)
{
    return anim != 0xC;
}

static __inline__ unsigned char IsTurn(int anim)
{
    return anim == 0x1A || anim == 0x1B;
}

static __inline__ Bool MayChange(int next, int anim, int turnDone)
{
    Bool result;

    result.value = IsNotForward(next) || !IsTurn(anim) || turnDone;
    return result;
}

void PostMotionUpdate__13GCP_WalkStateP16GiantClankPlayer(WalkState *self, GiantClankPlayer *player)
{
    int anim = player->anim;
    int turnDone = 0;
    VEC2 heading;
    float along;
    float blend;
    int next;

    if (anim == 0x1A || anim == 0x1B) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            self->delay = 0;
            turnDone = 1;
        }
    }
    if (self->delay > 0) {
        self->delay--;
        return;
    }
    GetHeading(&heading, &player->velocity, &player->facing);
    along = Along(&heading, &player->facing);
    blend = 0.15f;
    if (self->entered) {
        blend = 0.25f;
    }
    if (along >= 0.70710677f) {
        next = 0xC;
    } else if (along <= -0.70710677f) {
        next = 0xB;
    } else if (Across(&heading, &player->facing) > 0.0f) {
        next = 0xE;
    } else {
        next = 0xD;
    }
    if (next != anim) {
        if (next == 0xC && anim == 0xD) {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x1A, 0.0f, blend);
        } else if (next == 0xC && anim == 0xE) {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x1B, 0.0f, blend);
        } else if (MayChange(next, anim, turnDone).value) {
            if (player->machine.current == &player->stateArmed) {
                GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, next, player->moby->animState->time, blend);
            } else if (D_L05_00238370[anim].keepsTime) {
                GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, next,
                    GCP_AnimGetTime__FP16GiantClankPlayer(player), blend);
            } else {
                GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, next, 0.0f, blend);
            }
        }
        self->delay = 2;
    }
    self->entered = 0;
}
