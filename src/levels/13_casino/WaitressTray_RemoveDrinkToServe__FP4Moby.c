struct Moby;

struct TrayData {
    struct Moby *slots[4];
    unsigned char reserved;
    unsigned char index;
};

struct Moby {
    unsigned char reserved[0x58];
    struct TrayData *tray;
};

struct Moby *WaitressTray_RemoveDrinkToServe__FP4Moby(struct Moby *moby)
{
    struct TrayData *tray = moby->tray;
    struct Moby **slot = &tray->slots[tray->index];
    struct Moby *drink = *slot;

    *slot = 0;
    return drink;
}
