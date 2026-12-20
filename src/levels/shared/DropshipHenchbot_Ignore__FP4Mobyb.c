/* DropshipHenchbot_Ignore__FP4Mobyb -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the object linked from the moby carries the dropship henchbot kind id,
 * forwards the moby and the flag to the enemy dropship ignore routine.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_070FB8.c.
 */

struct Moby;

typedef struct DropshipObj {
    char pad[0x30];
    unsigned int id;                    /* 0x30 */
} DropshipObj;

typedef struct DropshipMoby {
    char pad[0x40];
    DropshipObj *obj;                   /* 0x40 */
} DropshipMoby;

extern void EnemyDropship_Ignore__FP4Mobyb(struct Moby *moby, int flag);

void DropshipHenchbot_Ignore__FP4Mobyb(DropshipMoby *self, int flag)
{
    if (self->obj->id == 0x564F5433) {
        EnemyDropship_Ignore__FP4Mobyb((struct Moby *)self, flag);
    }
}
