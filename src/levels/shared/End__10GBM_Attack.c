/* End__10GBM_Attack -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the attack: stops and frees the six electric-data slots of the
 * sub-record (clearing each one that is set), then destroys the particle
 * group when the sub-record's counter is below three.
 */

struct Electric_Data;
struct PAR_Group;

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);
extern void PAR_DestroyGroup__FP9PAR_Group(struct PAR_Group *group);

struct GBMAttackSub {
    unsigned int count00;       /* 0x00 */
    char pad_04[0x5C - 0x04];
    void *slot[6];              /* 0x5C: six slots */
};

struct GBMAttackCtx {
    char pad_00[0x0C];
    struct GBMAttackSub *sub;   /* 0x0C */
};

struct GBMAttack {
    char pad_00[0x04];
    struct GBMAttackCtx *ctx;   /* 0x04 */
};

void End__10GBM_Attack(struct GBMAttack *self)
{
    unsigned int i;
    void **slot;
    struct GBMAttackSub *sub;

    i = 0;
    sub = self->ctx->sub;
    slot = &sub->slot[0];

    do {
        if (*slot != 0) {
            Electric_Stop__FP13Electric_Data((struct Electric_Data *)*slot);
            Electric_FreePooledData__FP13Electric_Data((struct Electric_Data *)*slot);
            *slot = 0;
        }
        i++;
        slot++;
    } while (i < 6);

    if (sub->count00 < 3) {
        PAR_DestroyGroup__FP9PAR_Group((struct PAR_Group *)((char *)sub + 8));
    }
}
