/* UpdateMCStatus__14MemCardManagerb -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the state of both memory card ports. The caller either waits for the answers here or
 * starts the check as a job.
 * As in the retail code, a card that has just been found and one that was already known set the
 * same flag in two separate branches.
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

typedef struct MemCardManager {
    MemoryCard cards[2];                    /* 0x00 */
    unsigned char checks[4];                /* 0x20 */
} MemCardManager;

extern int sceMcGetInfo(int port, int slot, int *type, int *freeClusters, int *format);
extern int sceMcSync(int mode, int *cmd, int *result);
extern int JobStartMemCardCheckInfo__14MemCardManagerbN31(MemCardManager *self, int port0, int port1, int quick, int needFormatted);

void UpdateMCStatus__14MemCardManagerb(MemCardManager *self, int wait)
{
    int cmd;
    int result;
    int i;

    if (wait) {
        for (i = 0; i < 2; i++) {
            if (!IsPresent(&self->cards[i])) {
                sceMcGetInfo(i, 0, &self->cards[i].type, &self->cards[i].freeClusters, &self->cards[i].format);
            } else {
                sceMcGetInfo(i, 0, 0, 0, 0);
            }
            if (sceMcSync(0, &cmd, &result)) {
                if (!IsPresent(&self->cards[i]) && result == -1) {
                    self->cards[i].present = 1;
                } else if (result == 0) {
                    self->cards[i].present = 1;
                } else {
                    self->cards[i].present = 0;
                }
                self->cards[i].unformatted = result == -1;
            }
        }
    } else {
        JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 1, 0);
    }
}
