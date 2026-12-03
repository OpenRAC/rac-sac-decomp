/* FE.REL 0x026840, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x02684C (104 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

/* Clear the four save-slot records and release their attached data. */

struct SaveDataVtable {
    unsigned char prefix[0x10];
    short adjustment;
    void (*release)(void *data);
};

struct SaveData {
    unsigned char prefix[0xC];
    const struct SaveDataVtable *vtable;
};

struct SaveSlot {
    unsigned char state;
    unsigned char reserved[3];
    unsigned int field4;
    unsigned int field8;
    struct SaveData *data;
};

struct MemCardManager {
    unsigned char prefix[0x24];
    struct SaveSlot slots[4];
};

void ResetSaveSlot__14MemCardManager(struct MemCardManager *manager)
{
    struct SaveSlot *slot = manager->slots;
    unsigned int index = 0;

    do {
        struct SaveData *data = slot->data;

        ++index;
        slot->field8 = 0;
        slot->field4 = 0;
        slot->state = 0;
        if (data) {
            const struct SaveDataVtable *vtable = data->vtable;
            vtable->release((unsigned char *)data + vtable->adjustment);
            slot->data = 0;
        }
        ++slot;
    } while (index < 4);
}
