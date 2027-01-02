/* CanActivatePlayerDist__9CardShoot -- 308 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether the henchbot may throw cards at the player: another state is
 * active, enough time has passed since the recorded start frame, the player is near and
 * the line of fire is clear. Flag 8 of the bot's collision is set during the test.
 * The height of the eye point is stored once before the offset is added.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Collision {
    char pad_00[0x0C];
    unsigned short flags;      /* 0x0C */
} Collision;

typedef struct Henchbot {
    char pad_000[0x08];
    Collision collision;       /* 0x008 */
    char pad_018[0xF8];
    void *activeState;         /* 0x110 */
} Henchbot;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    Henchbot *state;           /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                /* 0x10 */
} StateMachine;

typedef struct CardShoot {
    int unk_00;
    StateMachine *machine;     /* 0x04 */
    char pad_08[0x08];
    unsigned int startFrame;   /* 0x10 */
} CardShoot;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int enemyTarget;  /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A one-byte truth value, as the C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsShotClearWithout(Collision *collision, const VEC3 *from, const VEC3 *to)
{
    int clear;

    collision->flags |= 8;
    clear = (unsigned char)MobyUtil_IsShotClear__FPC4VEC3T0b(from, to, 0) != 0;
    collision->flags &= ~8;
    return clear;
}

unsigned char CanActivatePlayerDist__9CardShoot(CardShoot *self)
{
    Moby *moby = self->machine->moby;
    Henchbot *bot = moby->state;
    float distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(g_pActivePlayer->enemyTarget, &moby->pos);
    VEC3 from;
    VEC3 to;
    Bool clear;

    if (bot->activeState == self) {
        return 0;
    }
    CopyVec3(&from, &moby->pos);
    from.y += 1.2f;
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &to, 0, 0);
    clear.value = 0;
    if (g_frameCount - self->startFrame > 375 && distSq < 16.0f) {
        clear.value = IsShotClearWithout(&bot->collision, &from, &to);
    }
    return clear.value;
}
