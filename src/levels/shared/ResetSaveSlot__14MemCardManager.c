/* ResetSaveSlot__14MemCardManager -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the four save slots and releases the data attached to them.
 */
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
    unsigned int i;

    for (i = 0; i < 4; i++) {
        struct SaveData *data = manager->slots[i].data;

        manager->slots[i].field8 = 0;
        manager->slots[i].field4 = 0;
        manager->slots[i].state = 0;
        if (data != 0) {
            data->vtable->release((char *)data + data->vtable->adjustment);
            manager->slots[i].data = 0;
        }
    }
}
