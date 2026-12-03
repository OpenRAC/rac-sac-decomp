/* Check the sentinel of each trail list for pending entries. */

struct BoatTrail {
    unsigned char prefix[4];
    struct BoatTrail *next;
    unsigned char rest[24];
};

unsigned int BoatTrail_IsEmpty__FP9BoatTraili(const struct BoatTrail *trail, int count)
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
