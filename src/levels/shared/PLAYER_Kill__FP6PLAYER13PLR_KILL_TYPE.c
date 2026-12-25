/* PLAYER_Kill__FP6PLAYER13PLR_KILL_TYPE -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the player through the handler of its function table, or with a blow whose
 * damage is a global value when the table has none. The kill type reaches the handler.
 * The result of the damage call is dropped.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef int PLR_KILL_TYPE;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0x40];
    void (*kill)(PLAYER *player, PLR_KILL_TYPE type); /* 0x40 */
} PLR_VTABLE;

struct PLAYER {
    char pad_000[0x20];
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
    char pad_264[0x310];
    const PLR_VTABLE *vtable; /* 0x574 */
};

extern float D_L01_002B8608;

extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

void PLAYER_Kill__FP6PLAYER13PLR_KILL_TYPE(PLAYER *self, PLR_KILL_TYPE type)
{
    if (self->vtable->kill != 0) {
        self->vtable->kill(self, type);
    } else {
        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(self, D_L01_002B8608, 13, 3, &self->pos, &self->forward, self->moby, 0);
    }
}
