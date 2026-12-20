/* MOBY_DestroyMobyFinal__FP4Mobyb -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks a moby destroyed and drops the active moby count; on a final
 * teardown it also deletes the object held through the pointer at 0x48 and
 * releases the object at 0x4C, clearing both references.
 */

struct AnimVtable {
    char pad_00[0x10];
    short adjust;                                 /* 0x10 */
    void (*destroy)(void *object, int flags);     /* 0x14 */
};

struct AnimObject {
    char pad_00[0x24];
    const struct AnimVtable *vtable;              /* 0x24 */
};

struct AnimHolder {
    struct AnimObject *object;                    /* 0x00 */
};

struct ExtraVtable {
    char pad_00[0x10];
    short adjust;                                 /* 0x10 */
    void (*release)(void *object);                /* 0x14 */
};

struct ExtraObject {
    char pad_00[0xC];
    const struct ExtraVtable *vtable;             /* 0x0C */
};

struct Moby {
    char pad_00[0x48];
    struct AnimHolder *anim;                      /* 0x48 */
    struct ExtraObject *extra;                    /* 0x4C */
};

extern int G_nActiveMobys;
extern void MOBY_SetDestroyed__FP4MobyUi(struct Moby *self, unsigned int value);

void MOBY_DestroyMobyFinal__FP4Mobyb(struct Moby *self, int final)
{
    MOBY_SetDestroyed__FP4MobyUi(self, 0);
    G_nActiveMobys--;
    if (final) {
        if (self->anim != 0) {
            struct AnimObject *object = self->anim->object;

            if (object != 0) {
                const struct AnimVtable *vtable = object->vtable;
                vtable->destroy((char *)object + vtable->adjust, 3);
                self->anim->object = 0;
            }
        }
        if (self->extra != 0) {
            const struct ExtraVtable *vtable = self->extra->vtable;
            vtable->release((char *)self->extra + vtable->adjust);
            self->extra = 0;
        }
    }
}
