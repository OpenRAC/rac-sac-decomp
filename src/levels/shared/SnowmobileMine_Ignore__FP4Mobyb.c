struct Moby;
extern void Snowmobile_Ignore__FP4Mobyb(struct Moby *moby, int ignore);
extern void EnemyVan_Ignore__FP4Mobyb(struct Moby *moby, int ignore);

struct Object_40 {
    unsigned char reserved_0[0x30];
    unsigned int class_id;
};

struct Moby {
    unsigned char reserved_0[0x40];
    struct Object_40 *field_40;
};

void SnowmobileMine_Ignore__FP4Mobyb(struct Moby *object, int ignore)
{
    unsigned int class_id;

    class_id = object->field_40->class_id;
    if (class_id != 0x49AF1A1A) {
        if (class_id == 0xCC7FCF15) {
            Snowmobile_Ignore__FP4Mobyb(object, ignore);
        }
    } else {
        EnemyVan_Ignore__FP4Mobyb(object, ignore);
    }
}
