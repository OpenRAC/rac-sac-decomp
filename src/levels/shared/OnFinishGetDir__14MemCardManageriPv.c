/* OnFinishGetDir__14MemCardManageriPv -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Completion callback for a memory card directory read. Depending on which
 * file was looked for, records in the card's flags whether it was found, and
 * reports a task error when the card failed. The last sign test is always true
 * once the other two cases have returned; the retail code makes it too, and keeps
 * the unreachable return after it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/OnFinishMkDir__14MemCardManageriPv.c.
 */

typedef struct GetDirTask {
    int port;                    /* 0x00 */
    int unk_04;                  /* 0x04 */
    unsigned char checkFolder;   /* 0x08 */
    unsigned char checkSpace;    /* 0x09 */
    unsigned char checkIcon;     /* 0x0A */
} GetDirTask;

typedef struct MemCardInfo {
    int unk_00[3];        /* 0x00 */
    unsigned int connected : 1;   /* 0x0C */
    unsigned int flag_1 : 1;
    unsigned int hasFolder : 1;
    unsigned int noIcon : 1;
    unsigned int noSpace : 1;
    unsigned int unk_5 : 27;
} MemCardInfo;

typedef struct MemCardTaskRec {
    int *params;       /* 0x00 */
    char pad_04[0x40];
} MemCardTaskRec;

typedef struct MemCardManager {
    MemCardInfo card[2];       /* 0x000 */
    char pad_020[0xD4];
    MemCardTaskRec tasks[8];   /* 0x0F4 */
    int field_314;             /* 0x314 */
    int field_318;             /* 0x318 */
} MemCardManager;

extern MemCardManager *_14MemCardManager$s_singletonInstance;
extern void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *msg, int a, int b, int c, int d);

int OnFinishGetDir__14MemCardManageriPv(int result, GetDirTask *task)
{
    MemCardManager *mgr;
    int idx;

    if (result > 0) {
        if (task->checkFolder) {
            _14MemCardManager$s_singletonInstance->card[task->port].hasFolder = 1;
        } else if (task->checkSpace) {
            _14MemCardManager$s_singletonInstance->card[task->port].noSpace = 0;
        } else if (task->checkIcon) {
            _14MemCardManager$s_singletonInstance->card[task->port].noIcon = 0;
        }
        return 1;
    }
    if (result == 0) {
        if (task->checkFolder) {
            _14MemCardManager$s_singletonInstance->card[task->port].hasFolder = 0;
        } else if (task->checkSpace) {
            _14MemCardManager$s_singletonInstance->card[task->port].noSpace = 1;
        } else if (task->checkIcon) {
            _14MemCardManager$s_singletonInstance->card[task->port].noIcon = 1;
        }
        return 0;
    }
    if (result < 0) {
        if (result < -5) {
            if (result >= -9) {
                mgr = _14MemCardManager$s_singletonInstance;
                idx = mgr->field_318;
                SetTaskError__14MemCardManagerPCciiii(mgr, 0, *mgr->tasks[idx].params, result, idx, mgr->field_314);
            }
        }
        return 0;
    }
    return 1;
}
