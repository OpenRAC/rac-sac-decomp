struct ScoreData {
    unsigned char reserved[0x3E8];
    unsigned int score;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ScoreData *data;
};

void ArenaAmoeboid_ChearParrent__FP4Moby(struct Moby *moby)
{
    if (moby != 0) {
        struct ScoreData *data = moby->data;
        data->score += 1;
    }
}
