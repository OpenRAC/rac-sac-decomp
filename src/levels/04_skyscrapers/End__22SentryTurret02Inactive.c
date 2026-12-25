/* End__22SentryTurret02Inactive -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the turret back: it is solid again, and its model is shown.
 */

typedef struct ApeObj ApeObj;

typedef struct {
    char pad_00[0x4C];
    ApeObj *object;     /* 0x4C */
    char pad_50[0x14];
    int flags;          /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} SentryTurret02Inactive;

extern void SentryTurret02_SetCollidable__FP4Mobyb(Moby *moby, int collidable);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

void End__22SentryTurret02Inactive(SentryTurret02Inactive *self)
{
    SentryTurret02_SetCollidable__FP4Mobyb(self->machine->moby, 1);
    if (self->machine->moby->object) {
        SetVisible__6ApeObjbT1(self->machine->moby->object, 1, 0);
        self->machine->moby->flags &= ~0x20;
    }
}
