/* QWARK_Deactivate__FP6PLAYER -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deactivates the player's QWARK: clears the player's target on its moby,
 * unlinks the QWARK record from the doubly linked list it sits in, and shows
 * the player again.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/04_metalis/LEVEL_04_1C73F0.c.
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

extern void ENEMYTARGET_RemoveTarget__FPC4Moby(void *moby);
extern void QWARK_Show__FP6PLAYERb(struct PLAYER *player, int flag);

void QWARK_Deactivate__FP6PLAYER(struct PLAYER *player)
{
    struct ListNode *node;
    struct ListNode *next;

    ENEMYTARGET_RemoveTarget__FPC4Moby(player->target);
    node = &player->node;
    if (node->prev != 0) {
        node->prev->next = node->next;
        next = node->next;
        if (next != 0)
            next->prev = node->prev;
        node->prev = 0;
    }
    QWARK_Show__FP6PLAYERb(player, 0);
}
