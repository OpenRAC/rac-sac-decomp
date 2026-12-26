/* RATCHET_PostUpdate__FP6PLAYERf -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the checks that follow Ratchet's update: weapon fire, slides, ledges,
 * rails, state changes, idles, timers and death. Counts the updates spent in the
 * current state and hands the moby's matrix to its drawn object.
 */
typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    float x, y, z;
} VEC3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    u128 row[4];
} AlignedMatrix;

typedef struct {
    char pad_00[0x10];
    AlignedMatrix mtx;              /* 0x10 */
} ApeObj;

typedef struct {
    VEC4 row[4];                    /* 0x00 */
    char pad_40[0x0C];
    ApeObj *object;                 /* 0x4C */
} Moby;

typedef struct {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x10];
    float health;                   /* 0x274 */
    char pad_278[0x4C];
    float updatesInState;           /* 0x2C4 */
    char pad_2C8[0x7EC];
    short state;                    /* 0xAB4 */
    short nextState;                /* 0xAB6 */
    short previousState;            /* 0xAB8 */
} PLAYER;

extern void RATCHET_HandleWeaponFireDirect__FP7RATCHET(PLAYER *self);
extern void RATCHET_TestSecFireWeapon__FP7RATCHET(PLAYER *self);
extern int SLIDE_TestEnterState__FP7RATCHET(PLAYER *self);
extern int LEDGEGRAB_TestEnterState__FP7RATCHET(PLAYER *self);
extern int GRINDRAIL_TestEnterState__FP7RATCHET(PLAYER *self);
extern void RATCHET_ChangeStates__FP7RATCHET(PLAYER *self);
extern void RATCHET_UpdateIdles__FP7RATCHET(PLAYER *self);
extern void RATCHET_UpdateTimers__FP7RATCHETf(PLAYER *self, float dt);
extern int RATCHET_IsDying__FPC7RATCHET(const PLAYER *self);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ void CopyMatrix(AlignedMatrix *out, const AlignedMatrix *in)
{
    u128 r0 = in->row[0];
    u128 r1 = in->row[1];
    u128 r2 = in->row[2];
    u128 r3 = in->row[3];

    out->row[0] = r0;
    out->row[1] = r1;
    out->row[2] = r2;
    out->row[3] = r3;
}

static __inline__ void SetRow(VEC3 *out, const VEC4 *in)
{
    float x = in->x; float y = in->y; float z = in->z;
    out->x = x; out->y = y; out->z = z;
}

static __inline__ void FromMoby(AlignedMatrix *out, const Moby *moby)
{
    SetRow((VEC3 *)&out->row[0], &moby->row[0]);
    SetRow((VEC3 *)&out->row[1], &moby->row[1]);
    SetRow((VEC3 *)&out->row[2], &moby->row[2]);
    SetRow((VEC3 *)&out->row[3], &moby->row[3]);
}

static __inline__ void SetMatrix(ApeObj *self, const AlignedMatrix *mtx)
{
    CopyMatrix(&self->mtx, mtx);
    Dirty__6ApeObj(self);
}

void RATCHET_PostUpdate__FP6PLAYERf(PLAYER *self, float dt)
{
    AlignedMatrix matrix;

    RATCHET_HandleWeaponFireDirect__FP7RATCHET(self);
    RATCHET_TestSecFireWeapon__FP7RATCHET(self);
    SLIDE_TestEnterState__FP7RATCHET(self);
    LEDGEGRAB_TestEnterState__FP7RATCHET(self);
    GRINDRAIL_TestEnterState__FP7RATCHET(self);
    RATCHET_ChangeStates__FP7RATCHET(self);
    RATCHET_UpdateIdles__FP7RATCHET(self);
    RATCHET_UpdateTimers__FP7RATCHETf(self, dt);
    if (!RATCHET_IsDying__FPC7RATCHET(self) && self->health <= 0.0f && self->state != 0x30)
        self->nextState = 0x24;
    if (self->state != self->previousState) {
        self->previousState = self->state;
        self->updatesInState = 0.0f;
    } else {
        self->updatesInState += 1.0f;
    }
    FromMoby(&matrix, self->moby);
    SetMatrix(self->moby->object, &matrix);
}
