//libraries
#include "raylib.h"
#include "logical.h"

// global var
typedef enum GameScreen { START_SCREEN = 0, GAMEPLAY, ENDING } GameScreen;
static GameScreen current_screen = START_SCREEN;
static Texture2D background;

static Tube* tubes = NULL;
static Ball* colored_balls[NUM_BALLS];

static int won=0;
static int move_count = 0;
static int selected_tube = -1;

// prototypes

void start_window_logic();

void start_window();
void paint_balls(int ball_index, int pos_x, int pos_y, int width, Color color); 
void draw_start(int pos_x, int pos_y, int tube_width, int tube_height, int space);
void handle_tube_selection(Vector2 mouse_pos, int pos_x, int pos_y, int tube_width, int tube_height, int space);
void game_logic();

void ending_window();


int main()
{
    srand(time(NULL));
    start_window();
    return 0;
}

void start_window_logic()
{
    DrawText("Color Sort Puzzle!", 210, 265, 50, LIGHTGRAY);
    DrawText("By Sofia Daniels", 735, 680, 25, PINK);

    //start button
    Rectangle start_button = { 350, 400, 200, 50 };
    DrawRectangleRec(start_button, GRAY);
    DrawText("Start Game", 380, 415, 25, BLACK);
    Vector2 mouse_position = GetMousePosition();

    if (CheckCollisionPointRec(mouse_position, start_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) 
    {
        current_screen = GAMEPLAY; 
    }
}

void start_window()
{
    const int screen_width = 950;  //x
    const int screen_height = 750; //y

    InitWindow(screen_width, screen_height, "COLOR SORT PUZZLE");
    SetTargetFPS(60);   
    create_balls(colored_balls);
    tubes = fill_stack(colored_balls);
    background = LoadTexture("game/assets/images/june19.jpg"); 

    InitAudioDevice();
    Music music = LoadMusicStream("game/assets/music/megalovania.mp3");
    music.looping = true;
    PlayMusicStream(music);

    while (!WindowShouldClose()) 
    { 
        UpdateMusicStream(music);
        BeginDrawing();
            DrawTexture(background, 0, 0, WHITE);
        switch(current_screen) 
        {
            case START_SCREEN: 
                start_window_logic();
                break;
            case GAMEPLAY: 
                game_logic();
                break;
            case ENDING:
                ending_window();
                break;
            default: 
                break;
        }
        EndDrawing();
    }
    UnloadTexture(background); 
    UnloadMusicStream(music); 
    CloseAudioDevice();
    for (int i = 0; i < NUM_BALLS; i++) 
    {
        free(colored_balls[i]);
    }
    free(tubes);
    CloseWindow();    
}


void paint_balls(int ball_index, int pos_x, int pos_y, int width, Color color)
{
    float radius = 20;
    int center_x = pos_x + width / 2;
    int center_y = pos_y - (radius * 2) - (ball_index * (radius * 2 + 5));
    
    DrawCircle(center_x, center_y, radius, color);
    DrawCircleLines(center_x, center_y, radius, BLACK); 
}

void draw_start(int pos_x, int pos_y, int tube_width, int tube_height, int space)
{
    if (tubes == NULL) 
    {
        tubes = fill_stack(colored_balls);
    }

    for (int i = 0; i < NUM_TUBES; i++)
    {
        DrawRectangle(pos_x, pos_y - tube_height, tube_width, tube_height, Fade(GRAY, 0.4f));
        DrawRectangleLines(pos_x, pos_y - tube_height, tube_width, tube_height, DARKGRAY);

        Ball* current_ball = tubes[i].top;
        Ball* ball_array[BALLS_PER_TUBE];
        int count = 0;

        while (current_ball != NULL && count < BALLS_PER_TUBE)
        {
            ball_array[count++] = current_ball;
            current_ball = current_ball->next;
        }

        for (int j = count - 1; j >= 0; j--)
        {
            Color ball_color = raylib_color(ball_array[j]->color);
            int ball_index_from_bottom = (count - 1) - j; 
            paint_balls(ball_index_from_bottom, pos_x, pos_y, tube_width, ball_color);
        }

        pos_x += tube_width + space;
    }
}

void handle_tube_selection(Vector2 mouse_pos, int pos_x, int pos_y, int tube_width, int tube_height, int space)
{
    for (int i = 0; i < NUM_TUBES; i++)
    {
        Rectangle tube_rect = 
        {
            (float)pos_x + i * (tube_width + space),
            (float)pos_y - tube_height,
            (float)tube_width, (float)tube_height
        };

        if (CheckCollisionPointRec(mouse_pos, tube_rect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (selected_tube == i)
            {
                selected_tube = -1;
            }
            else
            {
                selected_tube = i;
            }
        }

        if (selected_tube == i)
        {
            DrawRectangleLinesEx(tube_rect, 4, WHITE);
        }
    }
}

void game_logic()
{

    int pos_x = 140, pos_y = 500; 
    int tube_width = 125, tube_height = 300, space = 50;

    int previously_selected = selected_tube;

    Vector2 mouse_pos = GetMousePosition();
    handle_tube_selection(mouse_pos, pos_x, pos_y, tube_width, tube_height, space);

    if (previously_selected != -1 && selected_tube != -1 )
    {
        if (previously_selected != selected_tube)
        {
            Tube* source_tube = &tubes[previously_selected];
            Tube* destiny_tube = &tubes[selected_tube];

            if (move_ball(source_tube, destiny_tube))
            {
                selected_tube = -1;  
                move_count++;  
                if (win_game(tubes))
                {
                    won=1;
                    current_screen = ENDING;
                }
             }
            else
            {
                selected_tube = previously_selected;
            }
        } 
    }

    draw_start(140, pos_y, tube_width, tube_height, space); 

    //end game early
    Rectangle end_button = {350, 560, 200, 50 };
    DrawRectangleRec(end_button, GRAY);
    DrawText("End Game", 380, 575, 25, BLACK);
    Vector2 mouse_position = GetMousePosition();

    if (CheckCollisionPointRec(mouse_position, end_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) 
    {
        current_screen = ENDING; 
    }
}

void ending_window()
{
    DrawText("Thank you for playing !!", 200, 205, 50, LIGHTGRAY);
    if (won==1)
    {
        DrawText("CONGRATULATIONS",  250, 305, 60, BLUE);
        char buf[64];
        sprintf(buf, "Moves: %d", move_count);
        DrawText(buf, 380, 380, 30, LIGHTGRAY);
    }
    DrawText("By Sofia Daniels", 735, 680, 25, PINK);

}

    