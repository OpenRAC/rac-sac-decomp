/* PLAYER_Term__FP6PLAYER -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts a player down: leaves the player list, destroys the attached mobys, lets
 * the gadget clean up and destroys the player's own moby.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

typedef struct ListNode {
    struct ListNode *next;          /* 0x00 */
    char pad_04[0x10];
    struct ListNode **link;         /* 0x14 */
} ListNode;

typedef struct GadgetState {
    char pad_00[0x2C];
    void (*term)(PLAYER *player);   /* 0x2C */
} GadgetState;

struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x150];
    Moby *unk_3B4;                  /* 0x3B4 */
    Moby *unk_3B8;                  /* 0x3B8 */
    char pad_3BC[0x1B8];
    GadgetState *gadgets;           /* 0x574 */
    char pad_578[0x51C];
    ListNode node;                  /* 0xA94 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Unlink(ListNode *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0) {
            node->next->link = node->link;
        }
        node->link = 0;
    }
}

void PLAYER_Term__FP6PLAYER(PLAYER *self)
{
    Unlink(&self->node);
    if (self->unk_3B4 != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->unk_3B4, 1, 1, 1);
        self->unk_3B4 = 0;
    }
    if (self->unk_3B8 != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->unk_3B8, 1, 1, 1);
        self->unk_3B8 = 0;
    }
    if (self->gadgets->term != 0) {
        self->gadgets->term(self);
    }
    if (self->moby != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->moby, 1, 1, 1);
        self->moby = 0;
    }
}
