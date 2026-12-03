/* Check the sentinel of each trail list for pending entries. */

struct SnowTrail {
    unsigned char prefix[4];
    struct SnowTrail *next;
    unsigned char rest[20];
};

unsigned int SnowTrail_IsEmpty__FP9SnowTraili(const struct SnowTrail *trail, int count)
{
    int index = 0;

    if (count > 0) {
        do {
            ++index;
            if (trail->next != trail)
                return 0;
            ++trail;
        } while (index < count);
    }
    return 1;
}
