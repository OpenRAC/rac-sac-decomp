/* WaitressTray_Throw__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the flight of a waitress's tray: resets its ball physics and throws the
 * drinks that stand on it.
 */

typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x45];
    u8 mode;                                /* 0x45 */
    char pad_46[0x12];
    struct TrayState *state;                /* 0x58 */
} Moby;

typedef struct BALLPHYSICS_Body {
    char pad_00[0x38];
    u8 unk_38;                              /* 0x38 */
} BALLPHYSICS_Body;

typedef struct TrayState {
    Moby *drinks[4];                        /* 0x00 */
    u8 unk_10;                              /* 0x10 */
    u8 unk_11;                              /* 0x11 */
    int unk_14;                             /* 0x14 */
    char pad_18[8];
    BALLPHYSICS_Body body;                  /* 0x20 */
} TrayState;

extern char g_WaitressTray_physics[];
extern const char D_L13_0025FA20[];
extern const VEC3 D_L13_0029FA90;
extern const VEC3 D_L13_00299670;

extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, void *dispatcher, const void *config, const VEC3 *velocity, const VEC3 *up,
    float f0, float f1);
extern void Drink_Throw__FP4Moby(Moby *drink);

void WaitressTray_Throw__FP4Moby(Moby *self)
{
    TrayState *state = self->state;
    VEC3 up = D_L13_00299670;
    int i;

    self->mode = 7;
    BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
        &state->body, g_WaitressTray_physics, D_L13_0025FA20, &D_L13_0029FA90, &up, 0.0f, 1.0f);
    for (i = 0; i < 4; i++) {
        if (state->drinks[i] != 0) {
            Drink_Throw__FP4Moby(state->drinks[i]);
        }
    }
}
