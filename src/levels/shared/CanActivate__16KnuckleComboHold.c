/* CanActivate__16KnuckleComboHold -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the combo can be held: gadget 14 is transformed, button 0x40 is down
 * and there is ammo left.
 */

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;           /* 0x94 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct KnuckleComboHold {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int phase;                      /* 0x0C */
} KnuckleComboHold;

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;              /* 0x60 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);

/* A truth value as the state methods return it: one byte in a structure. */
typedef struct Bool {
    unsigned char value;
} Bool;

Bool CanActivate__16KnuckleComboHold(KnuckleComboHold *self)
{
    PLAYER *player = self->machine->player;
    Bool result = { 0 };
    GadgetData *data = GADGET_GetData__FUi(14);

    if (GADGET_IsTransformed__FUi(14) && (player->buttons & 0x40))
        result.value = data->ammo != 0;
    return result;
}
