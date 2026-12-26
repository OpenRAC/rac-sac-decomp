/* ExpatGondola_KockbackRestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restricts the knockback to the navigation area, then keeps the enemy inside
 * the bounds of its gondola.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    char pad_00[0x58];
    char navigate[0x98];      /* 0x58 */
    Moby *gondola;            /* 0xF0 */
} GondolaEnemyState;

extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, void *position, int clamp);
extern void Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(void *context, Moby *moby, const VEC3 *from, void *knockback);

void ExpatGondola_KockbackRestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(void *context, Moby *moby, const VEC3 *from, void *knockback)
{
    GondolaEnemyState *state = (GondolaEnemyState *)moby->state;

    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(context, moby, from, knockback);
    if (state->gondola != 0) {
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->pos, 1);
    }
}
