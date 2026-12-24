/* Update__15FloatUpTextType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the drawing of the floating texts, then counts their timers down
 * and gives the ones that ran out back to the free list.
 */

typedef struct FloatUpText {
    char pad_00[0x14];
    unsigned int timer;                 /* 0x14 */
    void *moby;                         /* 0x18 */
    struct FloatUpText *next;           /* 0x1C */
} FloatUpText;

typedef struct FloatUpTextList {
    FloatUpText *used;                  /* 0x00 */
    FloatUpText *free;                  /* 0x04 */
} FloatUpTextList;

typedef struct ActorBlock {
    struct ActorBlock *next;            /* 0x00 */
    char pad_04[8];
    FloatUpTextList *list;              /* 0x0C */
    int count;                          /* 0x10 */
} ActorBlock;

typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

extern tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender;
extern ActorBlock *D_L01_003B2C50;

extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(tCALLBACKQUEUE_DATA *queue, void (*callback)(void *), void *data);
extern void func_L01_123E30(void *data);

void Update__15FloatUpTextType(void)
{
    ActorBlock *block;

    CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePreRender, func_L01_123E30, 0);
    for (block = D_L01_003B2C50; block != 0; block = block->next) {
        FloatUpTextList *list = block->list;
        FloatUpText *previous = 0;
        FloatUpText *text = list->used;
        int count = block->count;

        while (text != 0) {
            FloatUpText *next = text->next;

            if (text->timer != 0 && --text->timer == 0) {
                if (previous != 0)
                    previous->next = next;
                else
                    list->used = next;
                text->next = list->free;
                list->free = text;
                count--;
            } else {
                previous = text;
            }
            text = next;
        }
        block->count = count;
    }
}
