/* func_L10_112B20 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation binding's update hook on the owner, destroys the
 * embedded animation context, then splices the list node held at the
 * object's list head into the tail link.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_202960.c
 * (list splice shape).
 */

typedef struct LinkNode LinkNode;

struct LinkNode {
    LinkNode *w00;                  /* 0x00 */
    char pad_04[0x10];
    LinkNode *w14;                  /* 0x14 */
};

typedef struct LWANIM_Binding {
    char pad_00[0x10];
    short off10;                    /* 0x10 */
    void (*fn14)(void *owner);      /* 0x14 */
} LWANIM_Binding;

typedef struct LWANIM_Owner {
    char pad_00[0xC];
    LWANIM_Binding *binding;        /* 0x0C */
} LWANIM_Owner;

typedef struct Obj {
    char pad_00[0x60];
    char ctx[0x54];                 /* 0x60 */
    LinkNode list;                  /* 0xB4 */
    LWANIM_Owner *anim;             /* 0xCC */
} Obj;

extern void LWANIM_ContextDestroy__FP14LWANIM_Context(void *ctx);

void func_L10_112B20(Obj *self)
{
    LWANIM_Owner *owner;
    LWANIM_Binding *binding;
    LinkNode *list;
    LinkNode *tail;

    owner = self->anim;
    binding = owner->binding;
    binding->fn14((char *)owner + binding->off10);
    LWANIM_ContextDestroy__FP14LWANIM_Context(self->ctx);
    list = &self->list;
    tail = list->w14;
    if (tail != 0) {
        tail->w00 = self->list.w00;
        if (self->list.w00 == 0) {
            list->w14 = 0;
        } else {
            self->list.w00->w14 = list->w14;
            list->w14 = 0;
        }
    }
}
