/* RATCHET_StrafeJointMod_Callback__FP4Moby -- 988 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adjusts Ratchet's joints after the animation: bends the body while he strafes or aims, turns the
 * two arm joints towards the aim direction, and enters or leaves the strafing state.
 * The retail code tests the strafing flag twice in a row, clears the fourth component of the aim
 * direction, which nothing reads, and converts the lean of a slow walk with an added zero.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct QUAT { float x, y, z, w; } QUAT;
struct RATCHET;

typedef struct MobySub {
    char pad_00[0xB8];
    struct RATCHET *player;         /* 0xB8 */
} MobySub;

typedef struct Moby {
    char pad_00[0x48];
    MobySub *sub;                   /* 0x48 */
} Moby;

typedef struct JointMod {
    char pad_00[0xB4];
    QUAT pitchTurn;                 /* 0xB4 */
    char pad_C4[0x24];
    QUAT yawTurn;                   /* 0xE8 */
    char pad_F8[0x10];
    float pitch;                    /* 0x108 */
    char pad_10C[4];
    float pitchSpeed;               /* 0x110 */
    float pitchAccel;               /* 0x114 */
    float pitchDecel;               /* 0x118 */
    float pitchMaxSpeed;            /* 0x11C */
    float yaw;                      /* 0x120 */
    char pad_124[4];
    float yawSpeed;                 /* 0x128 */
    float yawAccel;                 /* 0x12C */
    float yawDecel;                 /* 0x130 */
    float yawMaxSpeed;              /* 0x134 */
} JointMod;

typedef struct PLR_FLAGS {
    unsigned int flag_00 : 1;
    int canAim : 1;
    unsigned int flags_02 : 15;
    int aiming : 1;
    unsigned int flags_18 : 2;
    unsigned int strafing : 1;
    unsigned int flags_21 : 11;
    unsigned int field_04;
    unsigned int field_08;
    unsigned int field_0C;
} PLR_FLAGS;

typedef struct RATCHET {
    char pad_000[0x94];
    unsigned int buttons;           /* 0x94 */
    char pad_098[4];
    float stickX;                   /* 0x9C */
    float stickY;                   /* 0xA0 */
    char pad_0A4[0xC4];
    float speed;                    /* 0x168 */
    char pad_16C[0x40];
    VEC3 aimDir;                    /* 0x1AC */
    char pad_1B8[4];
    VEC3 yawDir;                    /* 0x1BC */
    VEC3 pitchDir;                  /* 0x1C8 */
    char pad_1D4[0x8C];
    Moby *moby;                     /* 0x260 */
    PLR_FLAGS flags;                /* 0x264 */
    char pad_274[4];
    unsigned long field_278;   /* 0x278 */
    char pad_280[0xC4];
    int moveMode;                   /* 0x344 */
    char pad_348[0x29];
    unsigned char hasWeapon;        /* 0x371 */
    char pad_372[0x42];
    Moby *weapon;                   /* 0x3B4 */
    char pad_3B8[4];
    JointMod joints;                /* 0x3BC */
    char pad_4F4[0x5C0];
    short state;                    /* 0xAB4 */
    short nextState;                /* 0xAB6 */
} RATCHET;

typedef struct GlobalVars {
    char pad_00[0x40];
    unsigned short strafeWithButtons; /* 0x40 */
} GlobalVars;

extern GlobalVars *pGV;
extern const VEC3 G_LeftVector;
extern void RATCHET_ModifyHeroJoints__FP4Moby(Moby *moby);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *player);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(RATCHET *player, int a, int b, int c, int d, float lean);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern void GU_AccelDescel_Ang__FPffT0fff(float *angle, float target, float *speed, float accel, float decel, float maxSpeed);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3 *axis);

/* The bool result of a method. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ unsigned char IsStrafing(const PLR_FLAGS *flags)
{
    return flags->strafing;
}

/* Whether he holds a weapon that he aims while he moves. */
static __inline__ Bool IsAimingWeapon(const RATCHET *self)
{
    Bool aiming;

    aiming.value = 0;
    if (self->weapon != 0 && self->hasWeapon)
        aiming.value = self->moveMode != 1;
    return aiming;
}

static __inline__ float DegToRad(float d)
{
    return d * 3.14159274f / 180.0f;
}

/* The lean for a walking speed, up to 20 degrees backwards. */
static __inline__ float GetLean(float speed)
{
    float lean = 0.0f;

    if (speed < 0.09f)
        lean = DegToRad(speed / 0.09f * -20.0f + lean);
    else
        lean = -0.349065870f;
    return lean;
}

static __inline__ void SetDirection(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 0.0f;
}

void RATCHET_StrafeJointMod_Callback__FP4Moby(Moby *moby)
{
    RATCHET *self;
    JointMod *joints;
    int onGround = 0;
    int jumping;
    int result;
    float lean;
    float pitch;
    float yaw;

    RATCHET_ModifyHeroJoints__FP4Moby(moby);
    self = moby->sub->player;
    if (self->state == 2 || self->state == 0 || self->state == 0x1C || self->state == 0x15 || self->state == 0x3E ||
        self->state == 0x3D || self->state == 0x37 || self->state == 0x31)
        onGround = 1;

    lean = 0.0f;
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 3) {
        if (self->state != 0 && self->state != 0x31) {
            if (MOBY_GetMobyAnim__FPC4Moby(self->moby) == 0x40)
                lean = 0.523598790f;
            else if (IsStrafing(&self->flags) && (pGV->strafeWithButtons ? (self->buttons & 2) : self->stickX < 0.0f))
                lean = 0.261799395f;
        } else {
            lean = 0.261799395f;
        }
    } else if (self->speed != 0.0f && WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 5 && self->flags.canAim != 0 && IsAimingWeapon(self).value) {
        const PLR_FLAGS *flags = &self->flags;

        if (!flags->strafing || (IsStrafing(flags) && (pGV->strafeWithButtons ? (self->buttons & 4) : self->stickY > 0.0f)))
            lean = GetLean(self->speed);
    }

    jumping = self->state == 0x1D;
    result = PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(self, self->state == 0x2D, self->moveMode != 1, onGround, jumping, lean);
    joints = &self->joints;
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 5 && self->hasWeapon && self->flags.aiming != 0 && !jumping) {
        VEC4 dir;

        SetDirection(&dir, &self->aimDir);
        pitch = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->pitchDir, (VEC3 *)&dir, 1);
        yaw = -VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->yawDir, (VEC3 *)&dir, 1);
    } else {
        pitch = 0.0f;
        yaw = 0.0f;
    }
    GU_AccelDescel_Ang__FPffT0fff(&joints->pitch, yaw, &joints->pitchSpeed, joints->pitchAccel, joints->pitchDecel, joints->pitchMaxSpeed);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&joints->pitchTurn, joints->pitch, &G_LeftVector);
    GU_AccelDescel_Ang__FPffT0fff(&joints->yaw, pitch, &joints->yawSpeed, joints->yawAccel, joints->yawDecel, joints->yawMaxSpeed);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&joints->yawTurn, joints->yaw, &G_LeftVector);
    if (result == 1)
        self->nextState = 0x2D;
    else if (result == 0)
        self->nextState = 2;
}
