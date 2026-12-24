/* Begin__14CrossbowAttack -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Equips the crossbow, clears the shot counter and the delay, and starts the
 * first shot.
 */

struct Moby;

typedef struct CrossbowData {
    struct Moby *shot;          /* 0x00 */
    float speed;                /* 0x04 */
    char pad_08[0xC];
    int shotCount;              /* 0x14 */
    int delay;                  /* 0x18 */
} CrossbowData;

typedef struct AttackContext {
    char pad_00[0xC];
    CrossbowData *data;         /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} AttackContext;

struct CrossbowAttack;

typedef struct CrossbowAttackVtbl {
    char pad_00[0x78];
    short start_delta;          /* 0x78 */
    short start_index;
    void (*start)(struct CrossbowAttack *self);     /* 0x7C */
} CrossbowAttackVtbl;

typedef struct CrossbowAttack {
    char pad_00[4];
    AttackContext *context;     /* 0x04 */
    CrossbowAttackVtbl *vtbl;   /* 0x08 */
} CrossbowAttack;

extern void RoboRatchet_EquipCrossbow__FP4Moby(struct Moby *moby);

void Begin__14CrossbowAttack(CrossbowAttack *self)
{
    CrossbowData *data;

    RoboRatchet_EquipCrossbow__FP4Moby(self->context->moby);
    data = self->context->data;
    data->shotCount = 0;
    data->delay = 0;
    self->vtbl->start((CrossbowAttack *)((char *)self + self->vtbl->start_delta));
}
