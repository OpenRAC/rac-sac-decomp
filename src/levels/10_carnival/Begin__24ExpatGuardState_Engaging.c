/* Begin__24ExpatGuardState_Engaging -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fight: resets the state, stands the guard upright, tells the Kingpin when
 * Clank was found close to him, and begins to strafe towards the target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct Navigate Navigate;
typedef struct Moby Moby;

typedef struct GuardData {
    char pad_00[0x24];
    Moby *kingpin;                  /* 0x24 */
    char pad_28[0xB0];
    QUAT aimTarget;                 /* 0xD8 */
} GuardData;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    GuardData *data;                /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_Engaging {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned int shots;             /* 0x0C */
    unsigned char strafeDelay;      /* 0x10 */
    unsigned char fireDelay;        /* 0x11 */
    unsigned char strafeRight;      /* 0x12 */
} ExpatGuardState_Engaging;

extern const VEC4 G_UpVector;
extern const QUAT D_L10_003ACD48;

extern float sqrtf(float x);
extern void SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(ExpatGuardState_Engaging *self, Moby *moby,
                                                                          Navigate *navigate, const VEC4 *pos);
extern int ExpatGuard_CloseToKingpin__FP4Moby(Moby *moby);
extern void Kingpin_GuardFoundClank__FP4Mobyb(Moby *kingpin, int captured);
extern void ChangeSubstate__24ExpatGuardState_EngagingUi(ExpatGuardState_Engaging *self, unsigned int substate);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f))
        Scale(v, 1.0f / sqrtf(square));
}

void Begin__24ExpatGuardState_Engaging(ExpatGuardState_Engaging *self)
{
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;
    Navigate *navigate = moby->navigate;

    self->shots = 0;
    self->strafeDelay = 0;
    self->fireDelay = 0;
    self->strafeRight = 1;
    SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &moby->pos);
    Cross(&moby->right, &G_UpVector, &moby->forward);
    moby->right.w = 0.0f;
    Normalize(&moby->right);
    Cross(&moby->up, &moby->forward, &moby->right);
    moby->up.w = 0.0f;
    if (ExpatGuard_CloseToKingpin__FP4Moby(moby))
        Kingpin_GuardFoundClank__FP4Mobyb(data->kingpin, 0);
    data->aimTarget = D_L10_003ACD48;
    ChangeSubstate__24ExpatGuardState_EngagingUi(self, 6);
}
