#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define H 12
#define W 12
#define OBSTACLE_RATIO 0.15

/* =================================
Structure Definitions
================================== */

// DO NOT MODIFY : Map structure - stores grid and goal position
typedef struct {
    char grid[H][W];
    int goal_x;
    int goal_y;
} Map;

// Car structure - stores current car position
typedef struct {
    int x; // TODO: current x cordinate
    int y; // TODO: current y cordinate
} Car;

/* =================================
 DO NOT MODIFY: Function Prototypes
================================== */
void init_map(Map *m);
void place_random_obstacles(Map *m, unsigned int seed);
void print_map(Map *m, Car *c);
int move_car(char dir, Map *m, Car *c);

static void clear_screen(void) {
#ifndef NO_CLEAR // for autograding NO_CLEAR
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
#endif
}


/* =================================
 Requirements : Complete the game implementation
================================== */
int main(void)
{
    Map map;
    Car car;

    unsigned int student_id = 0;
    char move_history[1024] = {0};
    int move_count = 0;
    int steps = 0;
    int ch;

    // ============================================
    // TODO 1: Read student ID and set seed
    // ============================================
    printf("Enter student ID: ");
    scanf("%u", &student_id);
    srand(student_id);

    // ============================================
    // TODO 2: Set initial positions
    // ============================================
    car.x = 0;
    car.y = 0;
    map.goal_x = H - 1;
    map.goal_y = W - 1;

    // ============================================
    // TODO 3: Initialize the map
    // ============================================
    init_map(&map);

    // ============================================
    // TODO 4: Place obstacles and mark S/G
    // ============================================
    place_random_obstacles(&map, student_id);
    map.grid[0][0] = 'S';
    map.grid[map.goal_x][map.goal_y] = 'G';

    // Clear leftover newline
    do { ch = getchar(); } while (ch != '\n' && ch != EOF);

    // ============================================
    // TODO 5: Main game loop
    // ============================================
    while (1) {
        print_map(&map, &car);

        printf("Move (W/A/S/D or Q to quit): ");
        char input;
        scanf(" %c", &input);

        move_history[move_count++] = input;

        if (input == 'Q' || input == 'q')
            break;

        int result = move_car(input, &map, &car);

        if (result == 1) { 
            steps++;
            break;
        }
        else if (result == 0) {
            steps++;
        }
        else {
            printf("Invalid move!\n");
        }
    }

    // ============================================
    // TODO 6: Print history and steps
    // ============================================
    printf("Move history: %s\n", move_history);
    printf("Total steps: %d\n", steps);
    
    return 0;
}

/* =================================
 DO NOT MODIFY
================================== */
void place_random_obstacles(Map *m, unsigned int seed)
{
    srand(seed);

    for (int i = 0; i < H; i++)
        m->grid[i][0] = '.';

    for (int j = 0; j < W; j++)
        m->grid[H-1][j] = '.';

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (j == 0 || i == H-1) continue;
            if ((i == 0 && j == 0) || (i == m->goal_x && j == m->goal_y)) continue;

            if (rand() % 100 < (OBSTACLE_RATIO * 100))
                m->grid[i][j] = '#';
        }
    }
}


/* =================================
 Requirements : Fill the map with '.'
==================================== */
void init_map(Map *m)
{
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            m->grid[i][j] = '.';
        }
    }
}


/* =================================
 Requirements : Print the entire map row by row
==================================== */
void print_map(Map *m, Car *c)
{
    clear_screen();
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (i == c->x && j == c->y)
                printf("C ");
            else
                printf("%c ", m->grid[i][j]);
        }
        printf("\n");
    }
}


/* =================================
 Requirements: Move the car
==================================== */
int move_car(char dir, Map *m, Car *c)
{
    int nx = c->x;
    int ny = c->y;

    if (dir == 'W' || dir == 'w') nx--;
    else if (dir == 'S' || dir == 's') nx++;
    else if (dir == 'A' || dir == 'a') ny--;
    else if (dir == 'D' || dir == 'd') ny++;
    else return -1;

    if (nx < 0 || nx >= H || ny < 0 || ny >= W)
        return -1;

    if (m->grid[nx][ny] == '#')
        return -1;

    c->x = nx;
    c->y = ny;

    if (nx == m->goal_x && ny == m->goal_y)
        return 1;

    return 0;
}
