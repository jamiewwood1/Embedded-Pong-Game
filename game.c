/*
Filename:
game.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "system.h"
#include "pacer.h"
#include "display.h"
#include "matrix.h"
#include "physics.h"
#include "control.h"
#include "ircom.h"
#include "blueled.h"
#include "score.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "timer.h"

#define PACER_RATE 500
#define DISPLAY_RATE 250 // for TinyGL and refresh rate
#define DRAW_RATE 50     // 1/5th of DISPLAY_RATE as 5 columns are rendered at a time
#define GAME_RATE 50     // how often controls are fished for
#define BALL_RATE 5      // how often the ball moves
#define SCORE_PERIOD 2000   // how long to display score
#define MESSAGE_RATE 10
#define TURN_US ~0
#define TURN_THEM 0

static uint8_t display_ticks = 0; // For display matrix refresh updates
static uint8_t display_ratio = PACER_RATE / DISPLAY_RATE;

static uint8_t draw_ticks = 0; // For matrix drawing updates
static uint8_t draw_ratio = PACER_RATE / DRAW_RATE;

static uint8_t game_ticks = 0; // For control logic updates
static uint8_t game_ratio = PACER_RATE / GAME_RATE;

static uint8_t ball_ticks = 0; // For ball movement updates
static uint8_t ball_ratio = PACER_RATE / BALL_RATE;

static uint8_t turn;
static uint8_t combo;

static Paddle_t paddle;
static Ball_t ball;

static uint8_t nav_input;

static uint8_t our_points;
static uint8_t their_points;


/* Draw on bitmap, provided paddle and ball locations */
void update_bitmap(void)
{
    if(draw_ticks >= draw_ratio) {
        draw_bitmap(&paddle, &ball);
        draw_ticks = 0;
    }
}

/* Refresh matrix columns, updates one column at a time */
void update_matrix(void)
{
    if(display_ticks >= display_ratio) {
        refresh_matrix();
        display_ticks = 0;
    }
}

/* Retrieves current input on the navswitch */
void update_input(void)
{
    if(game_ticks >= game_ratio) {
        // e.g read for navswitch input, change paddle position, update ball, transmit IR
        receive_navswitch_input(&nav_input);
        move_paddle(&paddle, nav_input);
        game_ticks = 0;
    }
}

/* Runs the game logic */
void game_logic(void)
{
    if (!turn && (combo == 0)) { // game not started
        if (ir_uart_read_ready_p()) { // if we get an IR transmission, make it OUR turn, and interpret ball position
            char char_read = ir_uart_getc();
            uint8_t received_message = (uint8_t)char_read; 
            receive_message(received_message, &ball);
            turn = TURN_US;
            ball_ticks = 0;
        } else if (nav_input == NAVSWITCH_PUSH) { // start game by pushing navswitch, and make it OUR turn
            turn = TURN_US;
            ball_reset(&ball);
            ball_ticks = 0;
        }
    } else if (turn) { // our turn
        if (ball_ticks >= ball_ratio) { // update ball position
            uint8_t paddle_miss = move_ball(&ball, paddle.x, &turn);
            if(ball.y == 0xFF) { // if the ball has reached top, send IR transmission and make it THEIR turn
                combo += 1;
                send_message_ball(&ball);
                turn = TURN_THEM;
            } else if(paddle_miss) { // if we miss the ball, send a loss message, reset paddle position and combo streak
                send_message_loss();
                paddle.x = MATRIX_MIDDLE_X;
                turn = TURN_THEM;
                combo = 0;
                their_points += 1;
                check_for_game_end(&our_points, &their_points); // check scores if it ends the game
                display_score(&our_points); // display our own score on the LED matrix
            }
            ball_ticks = 0;
        }
    } else { // their turn
        if (ir_uart_read_ready_p()) { // read message if ready
            char char_read = ir_uart_getc();
            uint8_t received_message = (uint8_t)char_read;
            if(received_message == GAME_LOSS_FRAME) { // if opponent declares they missed the ball, we get a point
                paddle.x = MATRIX_MIDDLE_X;
                turn = TURN_THEM;
                combo = 0;
                our_points += 1;
                check_for_game_end(&our_points, &their_points); // check scores if it ends the game
                display_score(&our_points); // display our own score on the LED matrix
            } else {
                receive_message(received_message, &ball); // interpret ball position and direction of movement
                turn = TURN_US;
                ball_ticks = 0;
                combo += 1;
            }
        }
    }
}

/* Main function. Initialize subsystems run tick incrementing, and update game logic. */
int main (void)
{
    // Initialize subsystems
    system_init();
    pacer_init(PACER_RATE);
    display_init();
    navswitch_init();
    bled_init();
    ir_uart_init();
    tinygl_init(PACER_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);

    // Initialize paddle and ball positions
    paddle = paddle_init(MATRIX_MIDDLE_X);
    ball = ball_init(MATRIX_MIDDLE_X, 0xFF, STRAIGHT, DOWN);
    
    // Reset navswitch input
    nav_input = 0xFF;

    turn = TURN_THEM;  // Keeps track if we have ball on our side or not
    combo = 0; // To track if match is ongoing or not

    our_points = 0;
    their_points = 0;

    while (1)
    {
        pacer_wait();
        
        // Increment ticks
        display_ticks += 1;
        draw_ticks += 1;
        game_ticks += 1;
        ball_ticks += 1;

        if (turn) { // For debugging
            bled_on();
        } else {
            bled_off();
        }

        update_bitmap(); // only draw once all columns have displayed once
        update_matrix(); // display each column on each refresh
        update_input();  // update game-logic (and inputs)
        
        game_logic();
    }
}
