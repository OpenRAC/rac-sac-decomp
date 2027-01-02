/* ClankHoverBoat_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damage handler of Clank's hover boat: deals with falls, ramming and hits while
 * hydrofoiling, and passes everything else to the hover vehicle's handler.
 */

typedef struct { float x, y, z, w; } VEC4;

typedef struct BoatState {
    char pad_00[0x1E];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0x1D5];
    float roll;                 /* 0x1F4 */
    char pad_1F8[0x78];
    unsigned char cameraLocked; /* 0x270 */
} BoatState;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    BoatState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;               /* 0x274 */
} PLAYER;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char unk_0D;       /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int ClankHoverBoat_IsHydrofoiling__FP4Moby(Moby *self);
extern int ClankVehicleHover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker);

int ClankHoverBoat_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    BoatState *state = self->state;

    if (self->flags & 8)
        return 1;
    if (g_skillPointTempData.unk_0D >= 1 && g_skillPointTempData.unk_0D < 0x40 && attacker != 0 && attacker->type != 0 && attacker->type->id == 0x4A2302D2)
        g_skillPointTempData.unk_0D = 0x80;
    if (type == 0x13) {
        PLAYER *player;

        if (!state->onGround)
            return 1;
        player = g_pActivePlayer;
        player->health -= damage;
        if (player->health <= 0.0f) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, g_cam_HasBeenUpdated ? g_cam_worldMat : 0);
            state->cameraLocked = 1;
            player->health = 0.0f;
            self->flags |= 8;
            return 3;
        }
    } else if (type == 2) {
        if (strength == 2) {
            state->roll = dir->x > 0.0f ? 9.5f * (1.0f / 25.0f) : -9.5f * (1.0f / 25.0f);
            return 2;
        }
    } else if (ClankHoverBoat_IsHydrofoiling__FP4Moby(self)) {
        if (attacker->type->id != 0xE9CCE8EF)
            return 1;
    }
    return ClankVehicleHover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(self, damage, type, strength, pos, dir, attacker);
}
