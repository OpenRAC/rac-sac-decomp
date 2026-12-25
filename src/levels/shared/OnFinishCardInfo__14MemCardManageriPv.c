/* OnFinishCardInfo__14MemCardManageriPv -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the result of a memory card check in the state of its port: presence, free space for a
 * save, and whether the card was put in or taken out since the last check. Returns false when the
 * card cannot be used. The retail code also keeps a second copy of the pointer to the card state,
 * which it uses to clear the state of a card that was taken out.
 */

typedef struct MemoryCard {
    int type;                               /* 0x00 */
    int format;                             /* 0x04 */
    int freeClusters;                       /* 0x08 */
    unsigned char present : 1;              /* 0x0C */
    unsigned int hasSpace : 1;
    unsigned int pad_2 : 4;
    unsigned int unformatted : 1;
    unsigned int quickCheck : 1;
    unsigned int inserted : 1;
    unsigned int removed : 1;
} MemoryCard;

/* Whether a card was found in the port. */
static __inline__ unsigned char IsPresent(const MemoryCard *card)
{
    return card->present;
}

/* Marks the card as newly put in when the port was empty until now. */
static __inline__ void SetInserted(MemoryCard *card)
{
    if (!IsPresent(card)) {
        card->inserted = 1;
    } else {
        card->inserted = 0;
    }
}

typedef struct MemCardManager {
    MemoryCard cards[2];                    /* 0x00 */
    unsigned char checks[4];                /* 0x20 */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

typedef struct MemCardInfoReq {
    int port;                               /* 0x00 */
    unsigned char quick;                    /* 0x04 */
    unsigned char needFormatted;            /* 0x05 */
    unsigned char sync;                     /* 0x06 */
} MemCardInfoReq;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern void __10MemoryCard(MemoryCard *self);
extern unsigned int GetTotalOfClusterUseForSave__14MemCardManager(void);

int OnFinishCardInfo__14MemCardManageriPv(int result, void *data)
{
    MemCardInfoReq *req = data;
    MemoryCard *card = &_14MemCardManager$s_singletonInstance.instance->cards[req->port];
    MemoryCard *slot = card;

    if (card->quickCheck && result >= -2) {
        SetInserted(card);
        card->present = 1;
        card->removed = 0;
    } else if (result >= -2) {
        if (card->format == 1) {
            if (card->freeClusters >= GetTotalOfClusterUseForSave__14MemCardManager()) {
                card->hasSpace = 1;
            } else {
                card->hasSpace = 0;
            }
            SetInserted(card);
            card->present = 1;
            card->removed = 0;
            card->unformatted = result == -1;
        } else {
            int inserted = 0;
            MemoryCard blank;

            if (!IsPresent(card)) {
                inserted = 1;
            }
            __10MemoryCard(&blank);
            *card = blank;
            card->inserted = inserted;
            card->present = 1;
            card->removed = 0;
        }
    } else {
        int removed = IsPresent(card);
        MemoryCard blank;

        __10MemoryCard(&blank);
        *slot = blank;
        card->inserted = 0;
        card->removed = removed;
    }
    _14MemCardManager$s_singletonInstance.instance->checks[req->port]++;
    if (req->needFormatted && result == -1) {
        return 0;
    }
    return result >= -1;
}
