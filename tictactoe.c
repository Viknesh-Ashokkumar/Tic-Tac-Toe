#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char board[3][3];
char current_player;

void init_board() {
    int i, j, num = 1;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            board[i][j] = '0' + num++;
    current_player = 'X';
}

void print_board() {
    printf("\n");
    printf(" %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[2][0], board[2][1], board[2][2]);
    printf("\n");
}

int check_win() {
    int i;
    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return 1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return 1;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return 1;
    return 0;
}

int check_draw() {
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O') return 0;
    return 1;
}

int make_move(int pos, char player) {
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] == '0' + pos) {
                board[i][j] = player;
                return 1;
            }
    return 0;
}

void computer_move() {
    int pos;
    printf("Computer is thinking...\n");
    srand(time(NULL));
    do {
        pos = (rand() % 9) + 1;
    } while (!make_move(pos, 'O'));
    printf("Computer chose position %d\n", pos);

    // Publish computer move via MQTT
    char cmd[200];
    sprintf(cmd, "mosquitto_pub -h localhost -p 1883 -t tictactoe/move -m 'O:%d'", pos);
    system(cmd);
}

int main() {
    int mode, pos, valid;
    char input[10];

    printf("=== Tic-Tac-Toe ===\n");
    printf("1 = 1 Player mode\n");
    printf("2 = 2 Player mode\n");
    printf("Select mode: ");
    scanf("%d", &mode);

    init_board();

    // Publish game start via MQTT
    system("mosquitto_pub -h localhost -p 1883 -t tictactoe/status -m 'Game Started'");

    while (1) {
        print_board();

        // Publish board state via MQTT
        char board_msg[100];
        sprintf(board_msg, "mosquitto_pub -h localhost -p 1883 -t tictactoe/board -m '%c%c%c%c%c%c%c%c%c'",
            board[0][0], board[0][1], board[0][2],
            board[1][0], board[1][1], board[1][2],
            board[2][0], board[2][1], board[2][2]);
        system(board_msg);

        if (mode == 1 && current_player == 'O') {
            computer_move();
        } else {
            printf("Player %c - enter position (1-9): ", current_player);
            scanf("%s", input);
            pos = atoi(input);

            if (pos < 1 || pos > 9) {
                printf("Invalid! Enter 1-9\n");
                continue;
            }

            valid = make_move(pos, current_player);
            if (!valid) {
                printf("Position taken! Try again.\n");
                continue;
            }

            // Publish player move via MQTT
            char cmd[200];
            sprintf(cmd, "mosquitto_pub -h localhost -p 1883 -t tictactoe/move -m '%c:%d'", current_player, pos);
            system(cmd);
        }

        if (check_win()) {
            print_board();
            printf("Player %c wins!\n", current_player);
            char result[50];
            sprintf(result, "mosquitto_pub -h localhost -p 1883 -t tictactoe/status -m 'Player %c wins!'", current_player);
            system(result);
            break;
        }

        if (check_draw()) {
            print_board();
            printf("It's a draw!\n");
            system("mosquitto_pub -h localhost -p 1883 -t tictactoe/status -m 'Draw!'");
            break;
        }

        current_player = (current_player == 'X') ? 'O' : 'X';
    }

    return 0;
}
