/* GetDesiredState__15HBA_GoToInitPos -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the desired state for the go-to-init-position behaviour: when the
 * owner's controller flag is clear, the henchbot go-to-target state is used,
 * otherwise the default state machine desired state is used.
 */

struct State;

typedef struct HBA_Controller {
    char pad_00[0x11C];
    int flag_11C;               /* 0x11C */
} HBA_Controller;

typedef struct HBA_Context {
    char pad_00[0x58];
    HBA_Controller *controller; /* 0x58 */
} HBA_Context;

typedef struct HBA_Owner {
    char pad_00[0x10];
    HBA_Context *context;       /* 0x10 */
} HBA_Owner;

typedef struct HBA_GoToInitPos {
    char pad_00[0x4];
    HBA_Owner *owner;           /* 0x4 */
} HBA_GoToInitPos;

extern struct State *GetDesiredState__18HenchbotGoToTarget(HBA_GoToInitPos *self);
extern struct State *GetDesiredStateDefault__12StateMachine(HBA_Owner *owner);

struct State *GetDesiredState__15HBA_GoToInitPos(HBA_GoToInitPos *self)
{
    HBA_Owner *owner = self->owner;

    if (owner->context->controller->flag_11C != 0) {
        return GetDesiredStateDefault__12StateMachine(owner);
    }
    return GetDesiredState__18HenchbotGoToTarget(self);
}
