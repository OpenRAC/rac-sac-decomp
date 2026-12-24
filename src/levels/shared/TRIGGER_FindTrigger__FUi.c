/* TRIGGER_FindTrigger__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the trigger of the current level whose id is the given one, or null
 * when there is none.
 */

typedef struct Trigger {
    char pad_00[0x84];
    unsigned int id;                /* 0x84 */
    char pad_88[4];
} Trigger;                          /* 0x8C */

typedef struct UberBog {
    char pad_00[0x4C];
    Trigger *triggers;              /* 0x4C */
    unsigned int triggerCount;      /* 0x50 */
} UberBog;

extern UberBog *G_UberBOG;

Trigger *TRIGGER_FindTrigger__FUi(unsigned int id)
{
    UberBog *bog = G_UberBOG;
    unsigned int i;

    if (bog == 0)
        return 0;
    for (i = 0; i < bog->triggerCount; i++) {
        Trigger *trigger = &bog->triggers[i];

        if (trigger->id == id)
            return trigger;
    }
    return 0;
}
