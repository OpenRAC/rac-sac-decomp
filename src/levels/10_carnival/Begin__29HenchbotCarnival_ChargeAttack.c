/* Begin__29HenchbotCarnival_ChargeAttack -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the charge: clears the flag at 0x1C of the attack's data and enters
 * the first substate.
 */

typedef struct ChargeAttackData {
    char pad_00[0x1C];
    unsigned char unk_1C;           /* 0x1C */
} ChargeAttackData;

typedef struct StateOwner {
    char pad_00[0xC];
    ChargeAttackData *data;         /* 0x0C */
} StateOwner;

typedef struct HenchbotCarnival_ChargeAttack {
    int unk_00;
    StateOwner *owner;              /* 0x04 */
} HenchbotCarnival_ChargeAttack;

extern void ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(HenchbotCarnival_ChargeAttack *self,
                                                             unsigned int substate);

void Begin__29HenchbotCarnival_ChargeAttack(HenchbotCarnival_ChargeAttack *self)
{
    self->owner->data->unk_1C = 0;
    ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(self, 0);
}
