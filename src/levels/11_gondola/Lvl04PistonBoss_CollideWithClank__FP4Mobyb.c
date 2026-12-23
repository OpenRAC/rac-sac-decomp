/* Lvl04PistonBoss_CollideWithClank__FP4Mobyb -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collides both halves of the piston boss with Clank, unless the boss faces upwards or
 * Clank is inside the trigger that hides it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Trigger Trigger;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct PistonBossParams {
    char pad_00[0x20];
    Moby *linked;                   /* 0x20 */
    char pad_24[0xC];
    unsigned char canPush;          /* 0x30 */
    char pad_31[3];
    float squash;                   /* 0x34 */
    char pad_38[0x10];
    Trigger *hideTrigger;           /* 0x48 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0x18];
    MATRIX4 matrix;                 /* 0x18 */
    MATRIX4 linkedMatrix;           /* 0x58 */
    char pad_98[0x4C];
    float field_E4;                 /* 0xE4 */
} PistonBossState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void Lvl04PistonBoss_Collide__FP4MobyPC4VEC4ff(Moby *self, const VEC4 *previous, float push, float size);

void Lvl04PistonBoss_CollideWithClank__FP4Mobyb(Moby *self, int push)
{
    PistonBossParams *params;

    if (self->matrix.row[2].y >= 0.7f)
        return;

    params = self->params;
    if (params->hideTrigger == 0
        || !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->hideTrigger, &g_pActivePlayer->pos)) {
        PistonBossState *state = self->state;
        float force;

        push = push && params->canPush;
        force = push ? params->squash : 0.0f;
        Lvl04PistonBoss_Collide__FP4MobyPC4VEC4ff(self, &state->matrix.row[0], force, state->field_E4);
        Lvl04PistonBoss_Collide__FP4MobyPC4VEC4ff(params->linked, &state->linkedMatrix.row[0], force, state->field_E4);
    }
}
