/* GCS_SetupTextTables__Fv -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once per level, counts the visible entries of every row of the visibility table and
 * turns the credits text into the capitals its font has.
 */

#define NUM_ROWS 64
#define NUM_COLUMNS 36
#define NUM_LINES 113
#define LINE_LENGTH 64

extern unsigned char D_L24_00223C90;
extern int visibilityCountsTable[NUM_ROWS];
extern unsigned char visibilityTable[NUM_ROWS][NUM_COLUMNS];
extern char D_L24_00222050[NUM_LINES][LINE_LENGTH];

extern unsigned int strlen(const char *s);

static __inline__ void ClearCounts(void)
{
    unsigned int row;

    for (row = 0; row < NUM_ROWS; row++)
        visibilityCountsTable[row] = 0;
}

static __inline__ int GetNextCount(int count, unsigned char visible)
{
    if (visible)
        return count + 1;
    return count;
}

static __inline__ int *CountAt(unsigned int row)
{
    return &visibilityCountsTable[row];
}

static __inline__ void AddEntry(int *count, unsigned char visible)
{
    *count = GetNextCount(*count, visible);
}

static __inline__ void CountVisible(void)
{
    unsigned int row;
    unsigned int column;

    for (row = 0; row < NUM_ROWS; row++) {
        for (column = 0; column < NUM_COLUMNS; column++)
            AddEntry(CountAt(row), visibilityTable[row][column]);
    }
}

void GCS_SetupTextTables__Fv(void)
{
    if (!D_L24_00223C90) {
        unsigned int i;

        D_L24_00223C90 = 1;
        ClearCounts();
        CountVisible();
        for (i = 0; i < NUM_LINES; i++) {
            unsigned int length = strlen(D_L24_00222050[i]);
            unsigned int j;

            for (j = 0; j < length; j++) {
                if (D_L24_00222050[i][j] >= 'a' && D_L24_00222050[i][j] <= 'z')
                    D_L24_00222050[i][j] -= 'a' - 'A';
                /* The accented letters sit behind Z in the font. */
                if (D_L24_00222050[i][j] == '\xE1')
                    D_L24_00222050[i][j] = '[';
                if (D_L24_00222050[i][j] == '\xF1')
                    D_L24_00222050[i][j] = '\\';
            }
        }
    }
}
