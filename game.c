#include <windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <conio.h>

void setCursorVisibility(BOOL visible) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = visible;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void clear_screen() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole == INVALID_HANDLE_VALUE) return;
    
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hConsole, &csbi)) return;
    
    DWORD cellCount = csbi.dwSize.X * csbi.dwSize.Y;
    COORD homeCoords = {0, 0};
    DWORD count;
    
    FillConsoleOutputCharacter(hConsole, ' ', cellCount, homeCoords, &count);
    
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, cellCount, homeCoords, &count);
    
    SetConsoleCursorPosition(hConsole, homeCoords);
}

void print_board(const int* board, int score) {
    clear_screen();
    int temp[4] = {0};
    for (int i = 0; i < 4; ++i) {
        int max_val = board[i];
        for (int j = 4; j < 16; j += 4) {
            if (board[i + j] > max_val) max_val = board[i + j];
        }
        int n = 1;
        while (max_val >= 10) {
            max_val /= 10;
            n++;
        }
        temp[i] = n;
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            printf("%*d ", temp[j], board[4 * i + j]);
        }
        printf("\n");
    }
    printf("\nScore: %d\n", score);
}

bool is_game_over(const int* board) {
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (board[row * 4 + col] == 0) return false;
            
            if (row + 1 < 4 && board[row * 4 + col] == board[(row + 1) * 4 + col]) return false;
            
            if (col + 1 < 4 && board[row * 4 + col] == board[row * 4 + col + 1]) return false;
        }
    }
    
    return true;
}

void spawn_block(int* board) {
    size_t rnd_idx;
    do {
        rnd_idx = rand() % 16;
    } while (board[rnd_idx] != 0);
    int rnd_num = (rand() % 2 + 1) * 2;
    board[rnd_idx] = rnd_num;
}

/*
Left: step = 1;
Right: step = -1;
Up: step = 4;
Down: step = -4;
*/
bool process_line(int* line, int step, int* score) {
    bool moved = false;
    
    int* dest = line;
    int* target = line + step;
    int i = 1;
    while (i < 4) {
        if (*target != 0) {
            if (*dest == 0) {
                *dest = *target;
                *target = 0;
                moved = true;
            } else if (*target == *dest) {
                *dest += *target;
                *target = 0;
                *score += *dest;
                dest += step;
                moved = true;
            } else {
                dest += step;
                if (dest != target) continue;
            }
        }
        target += step;
        i++;
    }
    return moved;
}

int game() {
    srand((unsigned int)time(NULL));
    
    setCursorVisibility(FALSE);
    
    int board[16] = {0};
    
    size_t rnd_idx = rand() % 16;
    board[rnd_idx] = 2;
    
    spawn_block(board);
    
    int score = 0;
    
    bool isRunning = true;
    print_board(board, score);
    while (isRunning) {
        int key = _getch();
        if (key == 224 || key == 0) {
            key = _getch();
            switch (key) {
                case 72: // Up
                {
                    bool changed = false;
                    for (int i = 0; i < 4; ++i) {
                        if (process_line(&board[i], 4, &score) == true) changed = true;
                    }
                    if (changed) {
                        spawn_block(board);
                        print_board(board, score);
                    }
                    break;
                }
                
                case 75: // Left
                {
                    bool changed = false;
                    for (int i = 0; i < 4; ++i) {
                        if (process_line(&board[i * 4], 1, &score) == true) changed = true;
                    }
                    if (changed) {
                        spawn_block(board);
                        print_board(board, score);
                    }
                    break;
                }
                
                case 77: // Right
                {
                    bool changed = false;
                    for (int i = 0; i < 4; ++i) {
                        if (process_line(&board[i * 4 + 3], -1, &score)) changed = true;
                    }
                    if (changed) {
                        spawn_block(board);
                        print_board(board, score);
                    }
                    break;
                }
                case 80: // Down
                {
                    bool changed = false;
                    for (int i = 0; i < 4; ++i) {
                        if (process_line(&board[i + 12], -4, &score)) changed = true;
                    }
                    if (changed) {
                        spawn_block(board);
                        print_board(board, score);
                    }
                    break;
                }
            }
        }
        isRunning = !is_game_over(board); 
        Sleep(25);
    }
    
    setCursorVisibility(TRUE);
    
    printf("GAME OVER!\n");
    printf("Press Enter to continue...");
    while (_getch() != '\r') { }
    printf("\n");
    
    return 0;
}

int main() {
    game();
    
    return 0;
}
