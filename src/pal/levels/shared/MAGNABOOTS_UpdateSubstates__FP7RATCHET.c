/* MAGNABOOTS_UpdateSubstates__FP7RATCHET -- 2580 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the current magnaboots substate of the player: standing, walking,
 * jumping, falling, landing, attacking, getting hit, first person aiming
 * and gadget use. Each one moves the player and may request the next substate.
 * As in the retail code, the head position and the down vector are computed and
 * stored but never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2];
    char *mixer;                    /* 0x48 */
} Moby;

typedef struct PlayerInput {
    VEC4 stick;                     /* 0x00 */
    float stickLength;              /* 0x10 */
    unsigned int pressed;           /* 0x14 */
    unsigned int held;              /* 0x18 */
} PlayerInput;

typedef struct EasedValue {
    float value;                    /* 0x00 */
    float target;                   /* 0x04 */
    float speed;                    /* 0x08 */
    float accel;                    /* 0x0C */
    float decel;                    /* 0x10 */
    float maxSpeed;                 /* 0x14 */
} EasedValue;

typedef struct PLAYER_GROUND_MOVES {
    float unk_00;
    float unk_04;                   /* 0x04 */
    char pad_08[0x18];
    float unk_20;                   /* 0x20 */
} PLAYER_GROUND_MOVES;

typedef struct RATCHET {
    char pad_000[0x80];
    PlayerInput input;              /* 0x080 */
    char pad_09C[0x5C];
    VEC4 moveDir;                   /* 0x0F8 */
    VEC4 wantedDir;                 /* 0x108 */
    char pad_118[0x10];
    float turnSpeed;                /* 0x128 */
    char pad_12C[0x8];
    EasedValue moveSpeed;           /* 0x134 */
    char pad_14C[0x18];
    float stickLength;              /* 0x164 */
    float animSpeed;                /* 0x168 */
    char pad_16C[0x80];
    VEC4 up;                        /* 0x1EC */
    char pad_1FC[0x64];
    Moby *moby;                     /* 0x260 */
    unsigned int flag_00 : 1;       /* 0x264 */
    unsigned int flag_01 : 1;
    unsigned int flag_02 : 3;
    unsigned int canFire : 1;
    unsigned int flag_06 : 10;
    unsigned int canIdle : 1;
    unsigned int flag_17 : 15;
    char pad_268[0x2C];
    float damageAngle;              /* 0x294 */
    char pad_298[0xAC];
    int gadget;                     /* 0x344 */
    char pad_348[0x29];
    unsigned char gadgetInHand;     /* 0x371 */
    char pad_372;
    unsigned char unk_373;          /* 0x373 */
    char pad_374[0x40];
    Moby *gadgetMoby;               /* 0x3B4 */
    char pad_3B8[0x4];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x6F6];
    short nextState;                /* 0xAB6 */
    char pad_AB8[0x2];
    unsigned short substate;        /* 0xABA */
    char pad_ABC[0x34];
    float landTimer;                /* 0xAF0 */
    char pad_AF4[0x1EC];
    int nextSubstate;               /* 0xCE0 */
    float speed;                    /* 0xCE4 */
} __attribute__((aligned(16))) RATCHET;

typedef RATCHET PLAYER;

typedef struct Bool {
    unsigned char value;
} Bool;

extern float D_L03_00296A5C;
extern PLAYER_GROUND_MOVES g_magna_gnd_move_spds;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void PLAYER_EnableSecondaryAnim__FP6PLAYER(PLAYER *self);
extern void PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(PLAYER *self, const PLAYER_GROUND_MOVES *moves, float a, float b, int c);
extern void MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(PLAYER *self, VEC4 *up);
extern void MAGNABOOTS_UpdateActionButtons__FP7RATCHETUiUi(RATCHET *self, unsigned int held, unsigned int pressed);
extern void MAGNABOOTS_checkWeapons__FP7RATCHET(RATCHET *self);
extern void MAGNABOOTS_checkGround__FP7RATCHET(RATCHET *self);
extern void MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(RATCHET *self, VEC4 *dir, float speed);
extern void MAGNABOOTS_JumpApplyGrav__FP7RATCHETf(RATCHET *self, float gravity);
extern void MAGNABOOTS_JumpSetPhase__FP7RATCHET(RATCHET *self);
extern void MAGNABOOTS_JumpFallCheckLanding__FP7RATCHET(RATCHET *self);
extern void MAGNABOOTS_FaceDamager__FP7RATCHETff(RATCHET *self, float rate, float angle);
extern void FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(PLAYER *self, MATRIX4 *matrix);
extern int FIRSTPERSON_CheckExitState__FP6PLAYER(PLAYER *self);
extern int FIRSTPERSON_CanFireGun__FP6PLAYER(PLAYER *self);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *self, int immediate);
extern Moby *Hypershot_GetTarget__FP4Moby(Moby *moby);

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Negate3(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void NormalizeSafe(VEC3 *v)
{
    float lengthSq;
    float inv;

    lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void NormalizeTo(VEC4 *out, const VEC4 *in)
{
    float lengthSq;
    float inv;

    lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ float ReadStick(PlayerInput *input, VEC4 *stick)
{
    float length = input->stickLength;

    *stick = input->stick;
    return length;
}

static __inline__ Bool IsGadgetInHand(RATCHET *self, int gadget)
{
    Bool result;

    result.value = self->gadgetInHand && self->gadget == gadget;
    return result;
}

void MAGNABOOTS_UpdateSubstates__FP7RATCHET(RATCHET *self)
{
    VEC3 head;
    VEC3 down;
    VEC4 stick;
    PlayerInput *input = &self->input;
    unsigned int held = input->held;
    unsigned int pressed = input->pressed;
    float length;
    float time;

    Add3(&down, (VEC3 *)&self->moby->matrix.up, (VEC3 *)&self->moby->matrix.right);
    NormalizeSafe(&down);
    Add3(&head, &down, (VEC3 *)&self->moby->matrix.pos);
    Negate3(&down);

    switch (self->substate) {
    case 0:
    stand:
        self->flag_01 = 1;
        self->canFire = 1;
        self->canIdle = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        length = ReadStick(input, &stick);
        self->stickLength = length;
        NormalizeTo(&self->wantedDir, &stick);
        MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(self, &self->up);
        MAGNABOOTS_UpdateActionButtons__FP7RATCHETUiUi(self, held, pressed);
        MAGNABOOTS_checkWeapons__FP7RATCHET(self);
        MAGNABOOTS_checkGround__FP7RATCHET(self);
        if (length >= 0.1f) {
            self->nextSubstate = 1;
        }
        break;

    case 1:
        self->flag_01 = 1;
        self->canFire = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        stick = input->stick;
        self->stickLength = input->stickLength;
        NormalizeTo(&self->wantedDir, &stick);
        MAGNABOOTS_UpdateActionButtons__FP7RATCHETUiUi(self, held, pressed);
        MAGNABOOTS_checkWeapons__FP7RATCHET(self);
        MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(self, &self->up);
        MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &self->moveDir, self->moveSpeed.value);
        MAGNABOOTS_checkGround__FP7RATCHET(self);
        if (self->stickLength < 0.1f) {
            self->moveSpeed.target = 0.0f;
        } else if (self->stickLength < 1.0f) {
            self->moveSpeed.target = D_L03_00296A5C * 0.5f;
        } else {
            self->moveSpeed.target = D_L03_00296A5C * 1.5f;
        }
        if (self->moveSpeed.target == 0.0f) {
            self->nextSubstate = 0;
            self->anim = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.125f, 0, 1, 0.0f);
        } else {
            self->animSpeed = self->speed;
            PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(self, &g_magna_gnd_move_spds, g_magna_gnd_move_spds.unk_20, g_magna_gnd_move_spds.unk_04, 1);
        }
        break;

    case 5:
        self->flag_01 = 1;
        time = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
        if (self->gadgetMoby && IsGadgetInHand(self, 1).value
            && MOBY_GetMobyAnim__FPC4Moby(self->gadgetMoby) != 2
            && !ANIM_IsBlending__FPC10ANIM_Mixer(self->gadgetMoby->mixer)) {
            MOBY_SnapMobyAnim__FP4MobyUif(self->gadgetMoby, 2, 0.0f);
        }
        if (time < 0.4f) {
            self->turnSpeed = 0.15f;
            stick = input->stick;
            self->stickLength = input->stickLength;
            Copy4(&self->wantedDir, &stick);
            MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(self, &self->up);
        }
        if (time >= 0.4f && time < 2.0f / 3.0f) {
            self->moveSpeed.target = 0.08f;
            GU_AccelDescel__FPffT0fff(&self->moveSpeed.value, self->moveSpeed.target, &self->moveSpeed.speed,
                                      self->moveSpeed.accel, self->moveSpeed.decel, self->moveSpeed.maxSpeed);
        } else {
            self->moveSpeed.target = 0.0f;
            GU_AccelDescel__FPffT0fff(&self->moveSpeed.value, self->moveSpeed.target, &self->moveSpeed.speed,
                                      self->moveSpeed.accel * 1.5f, self->moveSpeed.decel, self->moveSpeed.maxSpeed);
        }
        MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &self->moveDir, self->moveSpeed.value);
        MAGNABOOTS_checkGround__FP7RATCHET(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextSubstate = 0;
        }
        break;

    case 6:
        self->flag_01 = 1;
        if (self->moveSpeed.target != 0.0f) {
            self->nextSubstate = 1;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextSubstate = 0;
            self->anim = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.2f, 0, 1, 0.0f);
        }
        break;

    case 2:
    jump:
        MAGNABOOTS_JumpApplyGrav__FP7RATCHETf(self, -0.003f);
        MAGNABOOTS_JumpSetPhase__FP7RATCHET(self);
        MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(self, &self->up);
        MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &self->moveDir, self->moveSpeed.value);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextSubstate = 3;
        }
        break;

    case 3:
        MAGNABOOTS_JumpApplyGrav__FP7RATCHETf(self, -0.003f);
        MAGNABOOTS_JumpSetPhase__FP7RATCHET(self);
        MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(self, &self->up);
        MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &self->moveDir, self->moveSpeed.value);
        MAGNABOOTS_JumpFallCheckLanding__FP7RATCHET(self);
        break;

    case 4:
        self->flag_01 = 1;
        self->moveSpeed.target = 0.0f;
        GU_AccelDescel__FPffT0fff(&self->moveSpeed.value, self->moveSpeed.target, &self->moveSpeed.speed,
                                  self->moveSpeed.accel * 1.5f, self->moveSpeed.decel, self->moveSpeed.maxSpeed);
        MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &self->moveDir, self->moveSpeed.value);
        self->landTimer -= 1.0f / 25.0f;
        if (self->landTimer <= 0.0f) {
            goto stand;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextSubstate = 0;
        }
        break;

    case 7:
        self->flag_01 = 1;
        self->flag_00 = 1;
        MAGNABOOTS_checkGround__FP7RATCHET(self);
        time = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
        if (!ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer) && time > 5.0f / 6.0f) {
            float stickLength = ReadStick(input, &stick);

            self->stickLength = stickLength;
            if (stickLength >= 0.1f) {
                self->nextSubstate = 1;
            }
        } else {
            MAGNABOOTS_FaceDamager__FP7RATCHETff(self, 0.4f, self->damageAngle);
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextSubstate = 0;
        }
        break;

    case 8:
        MAGNABOOTS_FaceDamager__FP7RATCHETff(self, 1.0f / 3.0f, self->damageAngle);
        goto jump;

    case 9:
        if (self->gadgetMoby) {
            FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(self, &self->gadgetMoby->matrix);
        } else {
            FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(self, 0);
        }
        if (FIRSTPERSON_CheckExitState__FP6PLAYER(self)) {
            self->nextSubstate = 0;
        } else {
            self->canFire = FIRSTPERSON_CanFireGun__FP6PLAYER(self);
        }
        if (self->gadget == 0x16 && (self->input.pressed & 0x40) && self->gadgetMoby
            && Hypershot_GetTarget__FP4Moby(self->gadgetMoby)) {
            FIRSTPERSON_ExitState__FP6PLAYERb(self, 0);
            self->nextState = 0x21;
            self->unk_373 = 1;
        }
        break;

    case 10:
        if (self->gadgetMoby->mode != 0xB) {
            self->nextSubstate = 0;
        }
        MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(self, &self->up);
        MAGNABOOTS_checkGround__FP7RATCHET(self);
        break;
    }
}
