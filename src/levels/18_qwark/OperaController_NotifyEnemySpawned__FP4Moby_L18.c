struct ControllerData {
    unsigned char reserved[0x14];
    int count;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ControllerData *data;
};

struct OperaController {
    unsigned char reserved[0xC];
    struct Moby *moby;
};

extern struct OperaController *D_L18_214200;

void OperaController_NotifyEnemySpawned__FP4Moby(struct Moby *enemy)
{
    struct ControllerData *data = D_L18_214200->moby->data;
    data->count += 1;
}
