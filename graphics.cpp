#include <allegro5\allegro.h>
#include <allegro5\allegro_font.h>
#include <allegro5\allegro_ttf.h>
#include <allegro5\allegro_primitives.h>
#include <allegro5\allegro_native_dialog.h>
#include "logic.h"
#include <cstdlib>
#include <ctime>

void set_graphics_x_o(int x, int y, logic& game_logic, int& turn);
void draw_board();
void draw_x(int x, int y);
void draw_o(int x, int y);
void game_message(bool& gameover, logic& game_logic);
void turn_xo(int x, int y, int& turn, int boardx, int boardy, logic& game_logic);

int main(void)
{
    srand((unsigned int)time(0));

    logic game_logic;
    int posX = 0, posY = 0;
    int turn = 0; // 0 = human X, 1 = computer O
    bool gameover = false;

    ALLEGRO_DISPLAY* Screen = NULL;
    int width = 640, height = 480;

    if (!al_init())
        return -1;

    Screen = al_create_display(width, height);
    if (Screen == NULL)
        return -1;

    al_install_mouse();
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();

    ALLEGRO_EVENT_QUEUE* event_queue = al_create_event_queue();
    al_register_event_source(event_queue, al_get_display_event_source(Screen));
    al_register_event_source(event_queue, al_get_mouse_event_source());

    bool done = false;
    bool draw = false;

    game_logic.setup();

    al_clear_to_color(al_map_rgb(0, 0, 0));
    draw_board();
    game_message(gameover, game_logic);
    al_flip_display();

    while (!done && !gameover)
    {
        ALLEGRO_EVENT ev;
        al_wait_for_event(event_queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
        {
            done = true;
        }

        // Human X turn
        if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && turn == 0)
        {
            if (ev.mouse.button & 1)
            {
                posX = ev.mouse.x;
                posY = ev.mouse.y;
                draw = true;
            }
        }

        if (draw && turn == 0)
        {
            set_graphics_x_o(posX, posY, game_logic, turn);
            draw = false;

            game_message(gameover, game_logic);
            al_flip_display();
        }

        // Computer O turn
        if (turn == 1 && !gameover)
        {
            while (turn == 1)
            {
                int randomX = rand() % 640;
                int randomY = rand() % 375; // only board area

                set_graphics_x_o(randomX, randomY, game_logic, turn);
            }

            game_message(gameover, game_logic);
            al_flip_display();
        }
    }

    al_rest(5.0);
    al_destroy_event_queue(event_queue);
    al_destroy_display(Screen);

    return 0;
}

void draw_board()
{
    al_draw_line(0, 375, 640, 375, al_map_rgb(255, 0, 0), 2);
    al_draw_filled_rectangle(0, 376, 640, 480, al_map_rgb(200, 200, 200));

    al_draw_line(0, 125, 640, 125, al_map_rgb(255, 255, 255), 2);
    al_draw_line(0, 250, 640, 250, al_map_rgb(255, 255, 255), 2);
    al_draw_line(213, 0, 213, 375, al_map_rgb(255, 255, 255), 2);
    al_draw_line(426, 0, 426, 375, al_map_rgb(255, 255, 255), 2);
}

void draw_x(int x, int y)
{
    al_draw_line(x - 106, y - 62, x + 106, y + 62, al_map_rgb(255, 0, 0), 2);
    al_draw_line(x - 106, y + 62, x + 106, y - 62, al_map_rgb(255, 0, 0), 2);
}

void draw_o(int x, int y)
{
    al_draw_circle(x, y, 62, al_map_rgb(255, 255, 0), 4);
}

void turn_xo(int x, int y, int& turn, int boardx, int boardy, logic& game_logic)
{
    if (turn == 0)
    {
        if (game_logic.set_x(boardx, boardy))
        {
            draw_x(x, y);
            turn = 1;
        }
    }
    else
    {
        if (game_logic.set_o(boardx, boardy))
        {
            draw_o(x, y);
            turn = 0;
        }
    }
}

void set_graphics_x_o(int x, int y, logic& game_logic, int& turn)
{
    if ((x < 213) && (y < 125))
        turn_xo(106, 62, turn, 0, 0, game_logic);
    else if ((x > 213) && (x < 426) && (y < 125))
        turn_xo(319, 62, turn, 0, 1, game_logic);
    else if ((x > 426) && (y < 125))
        turn_xo(533, 62, turn, 0, 2, game_logic);
    else if ((x < 213) && (y > 125) && (y < 250))
        turn_xo(106, 186, turn, 1, 0, game_logic);
    else if ((x > 213) && (x < 426) && (y > 125) && (y < 250))
        turn_xo(319, 186, turn, 1, 1, game_logic);
    else if ((x > 426) && (y > 125) && (y < 250))
        turn_xo(533, 186, turn, 1, 2, game_logic);
    else if ((x < 213) && (y > 250) && (y < 375))
        turn_xo(106, 314, turn, 2, 0, game_logic);
    else if ((x > 213) && (x < 426) && (y > 250) && (y < 375))
        turn_xo(319, 314, turn, 2, 1, game_logic);
    else if ((x > 426) && (y > 250) && (y < 375))
        turn_xo(533, 314, turn, 2, 2, game_logic);
}

void game_message(bool& gameover, logic& game_logic)
{
    bool xwon = false, owon = false, tie = false;
    game_logic.done(tie, xwon, owon);

    ALLEGRO_FONT* font = al_load_font("GROBOLD.ttf", 24, 0);

    al_draw_filled_rectangle(0, 376, 640, 480, al_map_rgb(200, 200, 200));

    if (tie)
    {
        al_draw_text(font, al_map_rgb(255, 255, 255), 1, 400, ALLEGRO_ALIGN_LEFT, "The game is a tie -- screen will close shortly");
        gameover = true;
    }
    else if (xwon)
    {
        al_draw_text(font, al_map_rgb(255, 255, 255), 1, 400, ALLEGRO_ALIGN_LEFT, "X won the game -- screen will close shortly");
        gameover = true;
    }
    else if (owon)
    {
        al_draw_text(font, al_map_rgb(255, 255, 255), 1, 400, ALLEGRO_ALIGN_LEFT, "O won the game -- screen will close shortly");
        gameover = true;
    }
    else
    {
        al_draw_text(font, al_map_rgb(255, 255, 255), 1, 400, ALLEGRO_ALIGN_LEFT, "Pick a Square");
    }
}