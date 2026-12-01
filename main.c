#include "game2048.h"
#include "Tetris.h"
#include "tetris_screen.h"
#include "Minesweeper.h"
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "snake.h"
#define MENU_count 5
#define STAR_count 22

static void draw_menu(int sel) {
    const char* items[MENU_count] = { "TETRIS","SNAKE GAME","2048 GAME","MINESWEEPER","EXIT" };
    //게임의 메뉴 항목을 배열로 저장
    const char* desc[MENU_count] = { "Stack the blocks and clear lines","Eat the food and grow longer",
                                 "Merge tiles to reach the goal","Open every cell without a mine","Quit the program" };
    //선택된 게임 아래에 보여 줄 한 줄 설명
    const int bright[MENU_count] = { 11,10,14,12,7 };
    const int dark[MENU_count] = { 3,2,6,4,8 };
    //게임별 색: 선택된 항목은 밝은 색, 나머지는 같은 계열의 어두운 색
    const int stars[STAR_count][4] = {
        { 5,3,'*',14 },{ 12,5,'+',11 },{ 8,8,'.',8 },{ 18,4,'.',7 },{ 16,12,'*',13 },{ 6,15,'+',10 },
        { 13,19,'.',8 },{ 19,22,'*',12 },{ 7,24,'+',9 },{ 15,26,'.',7 },{ 4,11,'.',7 },
        { 62,3,'+',13 },{ 70,5,'*',11 },{ 74,9,'.',8 },{ 65,8,'.',7 },{ 60,13,'*',14 },{ 72,15,'+',12 },
        { 66,18,'.',8 },{ 75,21,'*',10 },{ 61,23,'+',9 },{ 69,25,'.',7 },{ 76,12,'.',7 } };
    //별 장식: {x, y, 문자, 색}
    const int rainbow[10] = { 12,6,14,10,11,9,13,12,6,14 };
    //COLLECTION 글자마다 다른 색

    set_color(8);
    gotoxy(1, 1); printf("+");
    for (int i = 0;i < 76;i++) printf("=");
    printf("+");
    for (int y = 2;y <= 27;y++) {
        gotoxy(1, y); printf("|");
        gotoxy(78, y); printf("|");
    }
    gotoxy(1, 28); printf("+");
    for (int i = 0;i < 76;i++) printf("=");
    printf("+");
    //화면 전체 테두리(회색)

    for (int i = 0;i < STAR_count;i++) {
        set_color(stars[i][3]);
        gotoxy(stars[i][0], stars[i][1]);
        printf("%c", stars[i][2]);
    }
    //별 장식 출력

    set_color(14);
    gotoxy(27, 3); printf("  ___    _    __  __  ___ ");
    gotoxy(27, 4); printf(" / __|  /_\\  |  \\/  || __|");
    gotoxy(27, 5); printf("| (_ | / _ \\ | |\\/| || _| ");
    gotoxy(27, 6); printf(" \\___|/_/ \\_\\|_|  |_||___|");
    for (int i = 0;i < 10;i++) {
        set_color(rainbow[i]);
        gotoxy(30 + i * 2, 8);
        printf("%c", "COLLECTION"[i]);
    }
    //게임의 제목 출력, 큰 글자 GAME(노란색) + 글자마다 색이 다른 COLLECTION

    set_color(8);
    gotoxy(24, 10); printf("+------------------------------+");
    for (int y = 11;y <= 21;y++) {
        gotoxy(24, y); printf("|");
        gotoxy(55, y); printf("|");
    }
    gotoxy(24, 22); printf("+------------------------------+");
    //메뉴를 감싸는 테두리 박스(회색)

    for (int i = 0;i < MENU_count;i++) {
        gotoxy(26, 12 + i * 2);
        if (sel == i) {
            set_color(bright[i] * 16);
            printf("  >>  %-22s", items[i]);
        }
        else {
            set_color(dark[i]);
            printf("      %-22s", items[i]);
        }
    }
    //게임의 메뉴 항목 출력, 선택된 항목은 게임 색 배경 + 검은 글자(색 = 글자색 0 + 배경색*16), 나머지는 어두운 색

    set_color(7);
    gotoxy(24, 24); printf("%-32s", "");
    set_color(bright[sel]);
    gotoxy(40 - (int)strlen(desc[sel]) / 2, 24);
    printf("%s", desc[sel]);
    //선택된 게임 설명, 이전 설명을 공백으로 지우고 가운데에 출력

    set_color(8);
    gotoxy(22, 26);
    printf("Up/Down : select    Enter : start");
    set_color(7);
    //맨 아래 조작 안내(회색), 출력 후 기본색으로 되돌리기
}

int main(void)
{
    int sel = 0;

    screen_console();
    screen_console();
    while (1) {
        draw_menu(sel);
        int key = _getch();//키 입력 대기
        if (key == 224) {
            key = _getch();// 방향키 입력 처리
            if (key == 72) sel = (sel + MENU_count - 1) % MENU_count;//
            else if (key == 80) sel = (sel + 1) % MENU_count;
        }//방향키 입력 처리, 위쪽 키는 sel을 감소시키고, 아래쪽 키는 sel을 증가시킴. 메뉴 항목 수를 고려하여 순환하도록 함
        else if (key == 13) {
            clear_screen();
            if (sel == 0) {
                tetris();
            }//선택된 항목이 0이면 tetris() 함수를 호출하여 테트리스 게임을 시작
            else if (sel == 1) {
                snake();
            }//선택된 항목이 1이면 snake() 함수를 호출하여 스네이크 게임을 시작
            else if (sel == 2) {
                run_2048();
            }//선택된 항목이 2이면 run_2048() 함수를 호출하여 2048 게임을 시작
            else if (sel == 3) {
                Minesweeper();
            }
            else if (sel == 4) {
                break;
            }//선택된 항목이 4이면 프로그램 종료
            clear_screen();
        }
    }
    clear_screen();
    return 0;
}