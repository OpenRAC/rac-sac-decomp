/* VehicleObstacle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages an obstacle: breakable ones burst into shrapnel with a sound, one kind
 * only when a mine hits it. Returns how the hit was taken.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[3]; /* 0x00 */
    VEC3 pos;    /* 0x24 */
} MATRIX43;

typedef struct LWSHRAPNEL_Group LWSHRAPNEL_Group;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct ObstacleParams {
    unsigned int kind; /* 0x00 */
    char pad_04[0x38];
    unsigned int breakSound; /* 0x3C */
} ObstacleParams;

typedef struct ObstacleState {
    VEC3 center;            /* 0x00 */
    ObstacleParams *params; /* 0x0C */
} ObstacleState;

typedef struct Moby {
    MATRIX4 matrix;      /* 0x00 */
    MobyType *type;      /* 0x40 */
    unsigned char form;  /* 0x44 */
    unsigned char mode;  /* 0x45 */
    char pad_46[0x12];
    ObstacleState *state; /* 0x58 */
    char pad_5C[8];
    int flags; /* 0x64 */
} Moby;

extern LWSHRAPNEL_Group **D_L08_001F06E8;

extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC8MATRIX43PPC4VEC3(LWSHRAPNEL_Group *group, const MATRIX43 *mat, const VEC3 **vecs);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern int VehicleObstacle_IsFakeBreakable__FP4Moby(Moby *self);

#define KIND_UNBREAKABLE 0x80D24A9D
#define KIND_MINE_ONLY 0x9980C819
#define TYPE_VEHICLE_MINE 0x33948147
#define SOUND_BANK 0x6DBE0EA3

static __inline__ void Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetBroken(Moby *self)
{
    self->mode = 1;
    self->flags |= 8;
}

static __inline__ void Break(Moby *self, ObstacleState *state, LWSHRAPNEL_Group *group)
{
    MATRIX43 mat;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&mat, &self->matrix);
    Copy(&mat.pos, &state->center);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC8MATRIX43PPC4VEC3(group, &mat, 0);
    SetBroken(self);
    if (state->params->breakSound != 0) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(SOUND_BANK, state->params->breakSound, &state->center, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
}

int VehicleObstacle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    ObstacleState *state;
    LWSHRAPNEL_Group *group;

    if (strength == 0) {
        return 1;
    }
    state = self->state;
    if (self->mode != 0) {
        return 1;
    }
    if (state->params->kind == KIND_UNBREAKABLE) {
        return 5;
    }
    group = D_L08_001F06E8[self->form];
    if (group != 0) {
        if (state->params->kind == KIND_MINE_ONLY) {
            if (attacker == 0 || attacker->type->id != TYPE_VEHICLE_MINE) {
                return 1;
            }
            Break(self, state, group);
            self->mode = 2;
        } else {
            Break(self, state, group);
        }
    } else if (VehicleObstacle_IsFakeBreakable__FP4Moby(self)) {
        SetBroken(self);
    }
    return 2;
}
