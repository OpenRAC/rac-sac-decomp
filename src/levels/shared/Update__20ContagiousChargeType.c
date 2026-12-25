/* Update__20ContagiousChargeType -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the timer of every active contagious charge; a charge whose timer
 * runs out is ended and moved to the free list of its pool. As in the retail code
 * the timer, already zero, is set to zero again after the two virtual calls.
 */

typedef struct VTableEntry {
    short delta; /* 0x00 */
    short index; /* 0x02 */
    int (*fn)(); /* 0x04 */
} VTableEntry;

typedef struct ContagiousCharge {
    char pad_00[0x8];
    const VTableEntry *vtable; /* 0x08 */
    char pad_0C[0xC];
    int timer; /* 0x18 */
    char pad_1C[0x4];
    struct Moby *owner; /* 0x20 */
    struct ContagiousCharge *next; /* 0x24 */
} ContagiousCharge;

typedef struct ChargePool {
    ContagiousCharge *active; /* 0x00 */
    ContagiousCharge *free; /* 0x04 */
} ChargePool;

typedef struct ChargeTroupe {
    struct ChargeTroupe *next; /* 0x00 */
    char pad_04[0x8];
    ChargePool *pool; /* 0x0C */
    int activeCount; /* 0x10 */
} ChargeTroupe;

extern ChargeTroupe *D_L01_003B2B98;

void Update__20ContagiousChargeType(void)
{
    ChargeTroupe *troupe;

    for (troupe = D_L01_003B2B98; troupe != 0; troupe = troupe->next) {
        ChargePool *pool = troupe->pool;
        ContagiousCharge *previous = 0;
        ContagiousCharge *charge = pool->active;
        int count = troupe->activeCount;

        while (charge != 0) {
            ContagiousCharge *next = charge->next;

            if (charge->timer != 0 && --charge->timer == 0) {
                charge->vtable[4].fn((char *)charge + charge->vtable[4].delta, charge->owner);
                charge->vtable[2].fn((char *)charge + charge->vtable[2].delta, charge->owner);
                charge->timer = 0;
                if (previous != 0) {
                    previous->next = next;
                } else {
                    pool->active = next;
                }
                charge->next = pool->free;
                pool->free = charge;
                count--;
            } else {
                previous = charge;
            }
            charge = next;
        }
        troupe->activeCount = count;
    }
}
