struct Moby;

struct GuardData {
    unsigned char reserved_00[0x24];
    struct Moby *kingpin;
    unsigned char reserved_28[0x28];
    float offset_x;
    float offset_z;
};

struct Moby {
    unsigned char reserved_00[0x30];
    float x, y, z;
    unsigned char reserved_3c[9];
    unsigned char state;
    unsigned char reserved_46[0x12];
    struct GuardData *data;
};

int ExpatGuard_KingpinInitialization__FP4MobyT0(struct Moby *guard, struct Moby *kingpin)
{
    struct GuardData *data = guard->data;

    data->kingpin = kingpin;
    data->offset_x = kingpin->x - guard->x;
    data->offset_z = kingpin->z - guard->z;
    guard->state = 0;
    return 1;
}
