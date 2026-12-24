/* Lvl04EggBuildingRubble_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the rubble of the egg building hidden, with its collision off.
 */

struct ApeObj;

typedef struct RubbleState {
    char pad_00[0x18];
    unsigned char collisionOn;      /* 0x18 */
} RubbleState;

typedef struct Moby {
    char pad_00[0x4C];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[8];
    RubbleState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xF];
    unsigned char updateDistance;   /* 0x77 */
} Moby;

extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);

int Lvl04EggBuildingRubble_Init__FP4Moby(Moby *self)
{
    self->state->collisionOn = 0;
    self->updateDistance = 60;
    self->flags |= 0x10;
    if (self->object != 0)
        SetVisible__6ApeObjbT1(self->object, 0, 0);
    return 1;
}
