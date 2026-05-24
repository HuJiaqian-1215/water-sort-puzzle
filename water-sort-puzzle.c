#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define FLASK_SIZE 3
#define RESET "\033[0m"
#define BG_BLACK "\033[40m"
#define BG_RED "\033[41m"
#define BG_GREEN "\033[42m"
#define BG_YELLOW "\033[43m"
#define BG_BLUE "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN "\033[46m"
#define BG_WHITE "\033[47m"

const char* getColor(int color)
{
    switch (color) {
        case 1: return BG_RED;
        case 2: return BG_GREEN;
        case 3: return BG_YELLOW;
        case 4: return BG_BLUE;
        case 5: return BG_MAGENTA;
        case 6: return BG_CYAN;
        case 7: return BG_WHITE;
        default: return RESET;
    }
}
typedef struct {
    int colorOfLiquid[FLASK_SIZE];
    int count;
} Bottle;


void printBottles(Bottle bottles[], int n)
{
    for(int level = FLASK_SIZE - 1; level >= 0; level--) 
    {
        for(int i = 0; i < n; i++) 
        {
            printf("|");

            if(level < bottles[i].count) 
            {
                int color = bottles[i].colorOfLiquid[level];
                printf("%s %s", getColor(color), RESET);
            } 
            else 
            {
                printf(" ");
            }

            printf("| ");
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        printf(" %d  ", i + 1);
    }

    printf("\n");
}

int canMove(Bottle bottles[], int from, int to)
{
    if (from == to) {
        return 0;
    }

    if (bottles[from].count == 0) {
        return 0;
    }

    if (bottles[to].count == FLASK_SIZE) {
        return 0;
    }

    if (bottles[to].count == 0) {
        return 1;
    }

    int sourceColor = bottles[from].colorOfLiquid[bottles[from].count - 1];
    int targetColor = bottles[to].colorOfLiquid[bottles[to].count - 1];

    if (sourceColor == targetColor) {
        return 1;
    }

    return 0;
}


void moveLiquid(Bottle bottles[], int from, int to)
{
    if (!canMove(bottles, from, to)) {
        printf("Invalid step!\n");
        return;
    }

    int color = bottles[from].colorOfLiquid[bottles[from].count - 1];

    bottles[from].count--;

    bottles[to].colorOfLiquid[bottles[to].count] = color;

    bottles[to].count++;
}


int isGameOver(Bottle bottles[], int n)
{
    for(int i = 0; i < n; i++) 
    {

        if(bottles[i].count == 0) 
        {
            continue;
        }

        if(bottles[i].count != FLASK_SIZE)
        {
            return 0;
        }
        
        for(int j = 1; j < bottles[i].count; j++) 
        {
            if(bottles[i].colorOfLiquid[j] != bottles[i].colorOfLiquid[0]) 
            {
                return 0;
            }
        }
    }

    return 1;
}

void initBottles(Bottle bottles[], int n)
{
    int totalLiquids = (n - 1) * FLASK_SIZE;
    int liquids[50];
    int index = 0;

    for(int i = 0; i < n; i++) 
    {
        bottles[i].count = 0;
    }

    for(int color = 1; color <= n - 1; color++) 
    {

        for(int j = 0; j < FLASK_SIZE; j++)
        {

            liquids[index] = color;
            index++;
        }
    }

    for(int i = 0; i < totalLiquids; i++) 
    {
        int r = rand() % totalLiquids;
        int temp = liquids[i];

        liquids[i] = liquids[r];
        liquids[r] = temp;
    }

    index = 0;

    for(int i = 0; i < n - 1; i++) 
    {

        for(int j = 0; j < FLASK_SIZE; j++)
         {

            bottles[i].colorOfLiquid[j] = liquids[index];
            bottles[i].count++;
            index++;
        }
    }
}


int main()
{
    int n;

    printf("Please entet the number of bottle: ");
    scanf("%d", &n);

    Bottle *bottles = malloc(n * sizeof(Bottle));

    if(bottles == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for(int i = 0; i < n; i++)
    {
        bottles[i].count = 0;
    }
    
    srand(time(NULL));

    initBottles(bottles, n);

    printBottles(bottles, n);

    while(!isGameOver(bottles, n)) 
    {
        char fromChar, toChar;
        int from, to;

        printBottles(bottles, n);

        printf("From (1-%d, q=quit): ", n);
        scanf(" %c", &fromChar);

        if(fromChar == 'q') 
        {
            break;
        }

        printf("To (1-%d, q=quit): ", n);
        scanf(" %c", &toChar);

        if(toChar == 'q') 
        {
            break;
        }

        from = fromChar - '0';
        to = toChar - '0';

        moveLiquid(bottles, from - 1, to - 1);
    }

    if (isGameOver(bottles, n)) 
    {
    printBottles(bottles, n);
    printf("Congratulations!\n");
    }

    free(bottles);

    return 0;

}
