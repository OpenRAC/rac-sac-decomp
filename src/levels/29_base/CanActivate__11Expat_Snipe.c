/* CanActivate__11Expat_Snipe -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the sniping state can start: the enemy is alerted, the state is
 * not in its cooldown, the player is within twenty-five meters, and the line from
 * the gun to the player's aim point, raised a little, is clear.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Body {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} Body;

typedef struct ExpatData {
    char pad_00[8];
    Body body;                      /* 0x08 */
    char pad_18[0x18];
    unsigned int mode;              /* 0x30 */
} ExpatData;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Expat_Snipe {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[9];
    unsigned char cooldown;         /* 0x11 */
} Expat_Snipe;

extern const VEC3 D_L29_002C0180;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern float ENEMYTARGET_GetTargetDist__FUiPC4VEC3(unsigned int index, const VEC3 *from);

static __inline__ int IsAlerted(const ExpatData *data)
{
    return data->mode == 3;
}

/* The one-byte result of a C++ bool function. */
typedef struct Bool {
    unsigned char value;
} Bool;

/* A line from the gun to the target. Flag 8 of the enemy's own body is set
 * while the line is traced. */
static __inline__ int HasClearShot(Moby *moby, VEC3 *target)
{
    ExpatData *data = moby->data;
    Body *body;
    VEC3 muzzle;
    unsigned char clear;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &moby->matrix, &D_L29_002C0180);
    body = &data->body;
    body->flags |= 8;
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, target, 0);
    body->flags &= ~8;
    return clear != 0;
}

static __inline__ Bool CanShoot(const Expat_Snipe *self, Moby *moby, VEC3 *target, float dist)
{
    Bool ready;

    ready.value = 0;
    if (self->cooldown == 0 && dist <= 25.0f && HasClearShot(moby, target)) {
        ready.value = 1;
    }
    return ready;
}

int CanActivate__11Expat_Snipe(Expat_Snipe *self)
{
    Moby *moby = self->machine->moby;
    VEC3 aim;
    float dist;

    if (!IsAlerted(moby->data)) {
        return 0;
    }
    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &aim);
    aim.y += 0.3f;
    dist = ENEMYTARGET_GetTargetDist__FUiPC4VEC3(0, (const VEC3 *)&moby->matrix.row[3]);
    return CanShoot(self, moby, &aim, dist).value;
}
