/* OnStartCardInfo__14MemCardManagerPv -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts to read the state of a memory card, with all its figures or only as a quick check. A
 * request that must be immediate waits for the card and hands a failure to the finish handler. When the
 * wait itself fails, the result word was never set; the retail code passes it on all the same.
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
extern int sceMcGetInfo(int port, int slot, int *type, int *freeClusters, int *format);
extern int sceMcSync(int mode, int *cmd, int *result);
extern int OnFinishCardInfo__14MemCardManageriPv(int result, void *data);

int OnStartCardInfo__14MemCardManagerPv(void *data)
{
    MemCardInfoReq *req = data;
    int cmd;
    int out;
    int result;

    if (!req->quick) {
        MemCardManager *mgr = _14MemCardManager$s_singletonInstance.instance;
        int *formats = &mgr->cards[0].format;   /* one every four words */

        result = sceMcGetInfo(req->port, 0, &mgr->cards[req->port].type, &mgr->cards[req->port].freeClusters, formats + req->port * 4);
        _14MemCardManager$s_singletonInstance.instance->cards[req->port].quickCheck = 0;
    } else {
        result = sceMcGetInfo(req->port, 0, 0, 0, 0);
        _14MemCardManager$s_singletonInstance.instance->cards[req->port].quickCheck = 1;
    }
    if (result < 0) {
        return 0;
    }
    if (req->sync) {
        if (sceMcSync(0, &cmd, &out) < 0) {
            return OnFinishCardInfo__14MemCardManageriPv(out, req);
        }
    }
    return 1;
}
