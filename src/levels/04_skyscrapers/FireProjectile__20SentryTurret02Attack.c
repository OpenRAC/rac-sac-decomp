struct ActorData {
    unsigned char reserved[0xF4];
    signed char field_f4;
};

struct Context2 {
    unsigned char reserved[0x58];
    struct ActorData *data;
};

struct Context1 {
    unsigned char reserved[0x10];
    struct Context2 *context_10;
};

struct Object {
    unsigned char reserved[0x4];
    struct Context1 *context_4;
};

void FireProjectile__20SentryTurret02Attack(struct Object *object)
{
    object->context_4->context_10->data->field_f4 = 1;
}
