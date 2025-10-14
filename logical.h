
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// constants
#define NUM_COLORS 3
#define NUM_TUBES 4
#define NUM_BALLS 18
#define BALLS_PER_TUBE 6

//structs
typedef struct Ball {
    char color[10];
    struct Ball *next;
} Ball; 

typedef struct Tube {
    Ball *top;
    int size;
} Tube;

//functions 

    //basic stack functions

int color_match(Tube *destiny, Tube *source)
{
    if (destiny->top == NULL) return 1; //if destiny tube is empty, move ok

    if (source->top == NULL) return 0; //if source tube is empty, no moves to make

    return strcmp(destiny->top->color, source->top->color) == 0; // else compare the colors from tubes
}

void push(Tube *tube, Ball *ball_to_add)
{   

    if (tube->size == BALLS_PER_TUBE) // case no space
    {
        return;
    }
    // else
    ball_to_add->next = tube->top;  // next ball in the tube equals the last top value
    tube->top = ball_to_add; // new top is the ball to add
    tube->size++; // one more ball in tube
}

Ball* pop(Tube *tube)
{
    if (tube->size == 0 || tube->top == NULL) // if size is zero no ball to pop
    {
        return NULL;
    }
    // else
    Ball *popped_ball = tube->top; // popped ball points to the tubes top value
    tube->top = tube->top->next; // tube top value updates to the next in the stack
    popped_ball->next = NULL; // the pointer to the ball changes to null bc ball is no longer

    tube->size--; // decrement bc one less ball
    return popped_ball;
}

Color raylib_color(const char* color_name)
{
    if (strcmp(color_name, "red") == 0) return RED;

    if (strcmp(color_name, "green") == 0) return GREEN;

    if (strcmp(color_name, "blue") == 0) return BLUE;

    return GRAY; 
}


    // game functions
void create_balls(Ball *colored_balls[])
{
    int color_counter[NUM_COLORS] = {6,6,6};
    char list[NUM_COLORS][10] = {"red", "green", "blue"};
    int i;

    // fill array
    for (int n=0; n<NUM_BALLS; n++)
    {
        colored_balls[n] = (Ball *)malloc(sizeof(Ball));
        do {
            i = rand() % NUM_COLORS;
        } while (color_counter[i] == 0); 

        strcpy(colored_balls[n]->color, list[i]);
        color_counter[i]--;
    }
}

Tube* fill_stack(Ball *colored_balls[])
{
    Tube* tubes = (Tube*)malloc(NUM_TUBES * sizeof(Tube));
    int ball_index = 0;

    for (int n=0; n < NUM_TUBES; n++)
    {
        tubes[n].top = NULL;
        tubes[n].size = 0;
    }
    
    for (int i = 0; i < NUM_TUBES - 1; i++) 
    {
        for (int j = BALLS_PER_TUBE - 1; j>=0; j--) 
        {
            push(&tubes[i], colored_balls[ball_index + j]);
        }
        ball_index+= BALLS_PER_TUBE;
    }
    return tubes;
}

int move_ball(Tube* source, Tube* destiny)
{
    if (color_match(destiny, source) && destiny->size < BALLS_PER_TUBE)
    {
        Ball* ball_to_move = pop(source);
        if (ball_to_move != NULL)
        {
            push(destiny, ball_to_move);
            return 1;
        }
    }
    return 0;
}

int check_tube(Tube* tube)
{
    if (tube->top == NULL)
    {
        return 1; // ok
    }

    Ball* current = tube->top;
    char* first_color = current->color;

    while (current != NULL) 
    {

        if (strcmp(current->color, first_color) != 0) 
        {
            return 0; // game not over
        }
        current = current->next;
    }
    return tube->size == BALLS_PER_TUBE;
}

int win_game(Tube* tubes)
{
    int empty_tube_found=0;

    for (int i=0; i< NUM_TUBES; i++)
    {
        if (tubes[i].top == NULL) 
        {
            empty_tube_found=1;
        }
        if (!check_tube(&tubes[i])) 
        {
            return 0; 
        }
    }
    return empty_tube_found;
}