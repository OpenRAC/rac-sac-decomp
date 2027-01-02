/* NightWatchmanMobile_Update__FP4Mobyf -- 496 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a patrolling night watchman: runs its state machine, fails the mission when
 * it leaves its calm states, and keeps its flashlight attached and flickering.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct State {
    char pad_00[0x24];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct Flashlight Flashlight;
typedef struct FlashlightParams FlashlightParams;
typedef struct CLANK CLANK;

typedef struct NightWatchmanContent {
    char pad_00[0x68];
    Flashlight *flashlight;         /* 0x68 */
    char pad_6C[0xC];
    float unk_78;                   /* 0x78 */
    VEC3 unk_7C;                    /* 0x7C */
    char pad_88[1];
    unsigned char unk_89;           /* 0x89 */
    char pad_8A[0xA];
    StateMachine machine;           /* 0x94 */
    State unk_A8;                   /* 0xA8 */
    State unk_CC;                   /* 0xCC */
} NightWatchmanContent;

typedef struct NightWatchmanParams {
    char pad_00[0x44];
    unsigned char unk_44;           /* 0x44 */
    char pad_45[2];
    unsigned char red;              /* 0x47 */
    unsigned char green;            /* 0x48 */
    unsigned char blue;             /* 0x49 */
} NightWatchmanParams;

typedef struct Moby {
    VEC4 matrix[4];                 /* 0x00 */
    char pad_40[0x14];
    NightWatchmanParams *params;    /* 0x54 */
    NightWatchmanContent *state;    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
} Moby;

extern CLANK *g_pActivePlayer;
extern const VEC3 D_L01_002AD468;
extern const FlashlightParams D_L01_0026C6F0;
extern void NightWatchmanRoot_PreUpdate__FP4Moby(Moby *moby);
extern void Update__12StateMachinef(StateMachine *self, float deltaTime);
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(CLANK *clank, Moby *moby, int text);
extern void Level01MuseumHelpManager_SetStealthTakeDownFailed__Fv(void);
extern void CameraFader_Update__FP4Moby(Moby *moby);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const VEC4 *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const VEC4 *matrix, const VEC3 *in);
extern void Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(Flashlight *flashlight, const MATRIX43 *matrix);
extern Flashlight *Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(const MATRIX43 *matrix, unsigned int color,
    const FlashlightParams *params);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const VEC4 *matrix, float radius, float height,
    unsigned int flags);

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void NightWatchmanMobile_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    NightWatchmanContent *state = self->state;
    NightWatchmanParams *params = self->params;
    StateMachine *machine;

    NightWatchmanRoot_PreUpdate__FP4Moby(self);
    machine = &state->machine;
    Update__12StateMachinef(machine, deltaTime);
    if (self->flags & 6) {
        return;
    }
    if (params->unk_44 != 0 && machine->current != &state->unk_CC && machine->current != &state->unk_A8) {
        CLANK_MissionFailed__FP5CLANKP4Mobyi(g_pActivePlayer, self, 0x7A5);
        Level01MuseumHelpManager_SetStealthTakeDownFailed__Fv();
    }
    if (state->machine.current == &state->unk_A8) {
        self->flags &= ~0x40;
        self->unk_68 = 0xFFFFFFFF;
    } else {
        CameraFader_Update__FP4Moby(self);
    }
    if (state->unk_89 != 0) {
        VEC3 offset;
        MATRIX43 matrix;

        AddVec3(&offset, &state->unk_7C, &D_L01_002AD468);
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, self->matrix);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&matrix.pos, self->matrix, &offset);
        if (state->flashlight != 0) {
            Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(state->flashlight, &matrix);
        } else {
            state->flashlight = Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(&matrix,
                0xFF000000 | (params->blue << 16) | (params->green << 8) | params->red, &D_L01_0026C6F0);
        }
        state->unk_78 += 1.0f / 50.0f;
        if (state->unk_78 > 1.0f) {
            state->unk_78 -= 1.0f;
        }
    }
    GU_DamageBreakables__FPC7MATRIX4ffUi(self->matrix, 0.4f, 0.2f, 0);
}
