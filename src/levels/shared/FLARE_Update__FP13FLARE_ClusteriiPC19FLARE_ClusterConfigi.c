/* FLARE_Update__FP13FLARE_ClusteriiPC19FLARE_ClusterConfigi -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns some flare clusters for a frame: the pulse of each cluster by its own step, then
 * the rotation and the pulse of each card by the steps of its configuration.
 */

/* A turning unit vector. */
typedef struct FLARE_Turn {
    float c, s;
} FLARE_Turn;

typedef struct FLARE_Card {
    FLARE_Turn turns[2];            /* 0x00 */
} FLARE_Card;

typedef struct FLARE_Cluster {
    FLARE_Turn turn;                /* 0x00 */
    FLARE_Turn step;                /* 0x08 */
    FLARE_Card cards[1];            /* 0x10 */
} FLARE_Cluster;

typedef struct FLARE_CardConfig {
    char pad_00[0x30];
    FLARE_Turn steps[2];            /* 0x30 */
} FLARE_CardConfig;

typedef struct FLARE_ClusterConfig {
    float size;                     /* 0x00 */
    float spacing;                  /* 0x04 */
    char pad_08[0x10];
    FLARE_CardConfig cards[1];      /* 0x18 */
} FLARE_ClusterConfig;

static __inline__ void Advance(FLARE_Turn *turn, const FLARE_Turn *step)
{
    float c = turn->c;
    float s = turn->s;
    float stepC = step->c;
    float stepS = step->s;

    turn->c = stepC * c - stepS * s;
    turn->s = stepC * s + stepS * c;
}

void FLARE_Update__FP13FLARE_ClusteriiPC19FLARE_ClusterConfigi(FLARE_Cluster *clusters, int stride, int count, const FLARE_ClusterConfig *config, int cards)
{
    FLARE_Cluster *cluster = clusters;
    FLARE_Cluster *end = (FLARE_Cluster *)((char *)clusters + count * stride);

    while (cluster != end) {
        FLARE_Card *card = cluster->cards;
        FLARE_Card *lastCard = card + cards;
        const FLARE_CardConfig *cardConfig = config->cards;

        Advance(&cluster->turn, &cluster->step);
        do {
            FLARE_Turn *turn = card->turns;
            FLARE_Turn *lastTurn = turn + 2;
            const FLARE_Turn *step = cardConfig->steps;

            do {
                Advance(turn, step);
                turn++;
                step++;
            } while (turn != lastTurn);
            card++;
            cardConfig++;
        } while (card != lastCard);
        cluster = (FLARE_Cluster *)((char *)cluster + stride);
    }
}
