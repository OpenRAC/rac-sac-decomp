struct ScoreData {
    unsigned char reserved[0x288];
    unsigned int score;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ScoreData *data;
};

void Amoeboid_ChearParrent__FP4Moby(struct Moby *moby)
{
    if (moby != 0) {
        struct ScoreData *data = moby->data;
        data->score += 1;
    }
}
