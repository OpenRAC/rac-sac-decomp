/* DirtTrail_DestroyEffect__FP15DirtTrailTroupe -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides and releases the models of all the trail's particles, then destroys the
 * troupe.
 */

struct ApeObj;

typedef struct ApeObjHook {
    char pad_00[0x10];
    short releaseOffset;            /* 0x10 */
    short pad_12;
    void (*release)(void *self);    /* 0x14 */
} ApeObjHook;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjHook *hook;               /* 0x0C */
} ApeObj;

typedef struct DirtTrailActor {
    char pad_00[0x44];
    ApeObj *object;                 /* 0x44 */
} DirtTrailActor;

/* A block of actors in the troupe's list. */
typedef struct DirtTrailGroup {
    struct DirtTrailGroup *next;    /* 0x00 */
    char pad_04[8];
    DirtTrailActor *actors;         /* 0x0C */
    int numActors;                  /* 0x10 */
} DirtTrailGroup;

typedef struct DirtTrailTroupe {
    char pad_00[8];
    DirtTrailGroup *groups;         /* 0x08 */
} DirtTrailTroupe;

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void ACTOR_DestroyTroupe__FP12ACTOR_Troupe(void *troupe);

void DirtTrail_DestroyEffect__FP15DirtTrailTroupe(DirtTrailTroupe *self)
{
    DirtTrailGroup *group;

    for (group = self->groups; group != 0; group = group->next) {
        DirtTrailActor *actor = group->actors;
        DirtTrailActor *end = actor + group->numActors;

        for (; actor != end; actor++) {
            if (actor->object != 0) {
                SetVisible__6ApeObjbT1(actor->object, 0, 0);
                actor->object->hook->release((char *)actor->object + actor->object->hook->releaseOffset);
                actor->object = 0;
            }
        }
    }
    ACTOR_DestroyTroupe__FP12ACTOR_Troupe(self);
}
