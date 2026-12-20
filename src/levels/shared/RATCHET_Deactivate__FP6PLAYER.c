/* RATCHET_Deactivate__FP6PLAYER -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the player's enemy target, shows the player again, and unlinks the
 * player's embedded list node from the list it is stored in.
 *
 * Adapted from rac5-sm-decomp src/levels/19_multiplayer_04/LEVEL_19_159A68.c.
 */
struct ListNode {
    struct ListNode *next;   /* 0x00 */
    char pad04[0x10];        /* 0x04 */
    struct ListNode *prev;   /* 0x14 */
};

struct PLAYER {
    char pad00[0x260];
    void *target;            /* 0x260 */
    char pad264[0xA94 - 0x264];
    struct ListNode node;    /* 0xA94 */
};

extern void ENEMYTARGET_RemoveTarget__FPC4Moby(const void *m);
extern void RATCHET_ShowPlayer__FP6PLAYERb(struct PLAYER *self, int show);

void RATCHET_Deactivate__FP6PLAYER(struct PLAYER *self)
{
    struct ListNode *v;
    struct ListNode *p;
    struct ListNode *q;

    ENEMYTARGET_RemoveTarget__FPC4Moby(self->target);
    RATCHET_ShowPlayer__FP6PLAYERb(self, 0);
    v = &self->node;
    p = v->prev;
    if (p == 0) {
        return;
    }
    p->next = v->next;
    q = v->next;
    if (q == 0) {
        v->prev = 0;
        return;
    }
    q->prev = v->prev;
    v->prev = 0;
}
