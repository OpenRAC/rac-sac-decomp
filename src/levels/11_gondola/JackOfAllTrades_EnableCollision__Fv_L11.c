struct CollisionData {
    unsigned char reserved[0xC];
    unsigned short flags;
};

struct ObjectData {
    unsigned char reserved[8];
    struct CollisionData collision;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ObjectData *data;
};

extern struct Moby *D_L11_284EB8;

void JackOfAllTrades_EnableCollision__Fv(void)
{
    struct CollisionData *collision = &D_L11_284EB8->data->collision;
    collision->flags = collision->flags & 0xFFF7;
}
