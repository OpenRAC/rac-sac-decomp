/* GCP_SetState__FP16GiantClankPlayer11GCP_StateID -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the giant Clank player's selected state and notifies the
 * outgoing and incoming state objects through their method tables.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1743F0.c.
 */

struct GCP_StateMethod {
    short adjust;               /* 0x00 */
    short pad;                  /* 0x02 */
    void (*call)(void *, void *);   /* 0x04 */
};

struct GCP_StateObj {
    struct GCP_StateMethod *table;  /* 0x00 */
};

struct GiantClankPlayer {
    char pad_00[0xAF0];
    int selected;                   /* 0xAF0 */
    struct GCP_StateObj *current;   /* 0xAF4 */
    struct GCP_StateObj *slots[0];  /* 0xAF8 */
};

void GCP_SetState__FP16GiantClankPlayer11GCP_StateID(struct GiantClankPlayer *self, int state)
{
    struct GCP_StateObj *old = self->current;
    struct GCP_StateMethod *m = &old->table[4];
    m->call((char *)old + m->adjust, self);

    self->selected = state;
    self->current = self->slots[state];

    m = &self->current->table[3];
    m->call((char *)self->current + m->adjust, self);
}
