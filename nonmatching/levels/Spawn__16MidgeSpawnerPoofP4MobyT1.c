/* Spawn__16MidgeSpawnerPoofP4MobyT1 -- 48 bytes. LEVEL19.REL 0x245240 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 12 words differ.
 * Same instructions as retail, but the linked item pointer lands in a
 * different temporary, so the offset load, the function pointer load and
 * the call register all swap. Register allocation.
 *
 * Stores the moby argument into the object, then forwards a virtual call
 * through the linked item's function pointer, adjusting the this pointer by
 * the item's stored offset and passing the third argument.
 *
 * Reopen with the item's offset and function pointer declared as typed
 * members and the call written as one expression with no locals, so both
 * loads come from a single pointer.
 */
typedef struct Item {
    char pad_00[0x18];
    short off;                  /* 0x18 */
    short pad_1a;
    void (*fn)(char *, char *); /* 0x1C */
} Item;

typedef struct Poof {
    char pad_00[0x8];
    Item *item;                 /* 0x08 */
    char *arg;                  /* 0x0C */
} Poof;

void Spawn__16MidgeSpawnerPoofP4MobyT1(Poof *self, char *moby, char *arg)
{
    Item *item;
    short off;

    self->arg = moby;
    item = self->item;
    off = item->off;
    item->fn((char *)self + off, arg);
}
