/* Begin__28HenchbotGondola_ChargeAttack -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins the charge attack in its first substate.
 */

typedef struct ChargeData {
    char pad_00[0x1C];
    unsigned char unk_1C;           /* 0x1C */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data;               /* 0x0C */
} StateMachine;

typedef struct HenchbotGondola_ChargeAttack {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_ChargeAttack;

extern void ChangeSubstate__28HenchbotGondola_ChargeAttackUi(HenchbotGondola_ChargeAttack *self, unsigned int substate);

void Begin__28HenchbotGondola_ChargeAttack(HenchbotGondola_ChargeAttack *self)
{
    self->machine->data->unk_1C = 0;
    ChangeSubstate__28HenchbotGondola_ChargeAttackUi(self, 0);
}
