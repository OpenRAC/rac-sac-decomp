/* Begin__23ExpatGondola_ChargeShot -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the charge-shot state: clears the record flag, stores whether the
 * player is on the gondola, switches to the initial substate and links the
 * state object back to itself.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_17B500.c (record and link shape).
 */

struct Moby;

extern struct Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(struct Moby *moby);
extern void ChangeSubstate__23ExpatGondola_ChargeShotUi(struct ExpatGondola_ChargeShot *self, unsigned int substate);

struct ChargeShotRecord {
    unsigned char flag00;           /* 0x00 */
    unsigned char pad01[7];
    int result08;                   /* 0x08 */
};

struct ChargeShotLink {
    unsigned char pad00[0xC];
    struct ChargeShotRecord *rec;   /* 0x0C */
    struct Moby *moby;              /* 0x10 */
};

struct GondolaData {
    unsigned char pad00[0x20];
    struct Moby *gondola;           /* 0x20 */
};

struct Moby {
    unsigned char pad00[0x58];
    struct GondolaData *data;       /* 0x58 */
};

struct ExpatGondola_ChargeShot {
    unsigned char pad00[4];
    struct ChargeShotLink *link;    /* 0x04 */
    unsigned char pad08[4];
    struct ExpatGondola_ChargeShot *self_ref;   /* 0x0C */
};

void Begin__23ExpatGondola_ChargeShot(struct ExpatGondola_ChargeShot *self)
{
    struct ChargeShotLink *link = self->link;
    struct Moby *moby = link->moby;
    struct ChargeShotRecord *rec = link->rec;
    struct GondolaData *data = moby->data;

    rec->flag00 = 0;
    rec->result08 = (int)Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(data->gondola);
    ChangeSubstate__23ExpatGondola_ChargeShotUi(self, 0);
    self->self_ref = self;
}
