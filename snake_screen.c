// screen.c
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include "snake_screen.h"

void snake_screen_console(void) {
    system("chcp 65001>nul");//UTF-8로 설정(한글 오류 피함)
    CONSOLE_CURSOR_INFO ci = { 1, FALSE };   // 커서 숨기기
    //CONSOLE_CURSOR_INFO:커서의 속성을 정의하는 struct,{커서의 크기(1~100),보일수 있는가(TURE/FALSE)}
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
    //GetStdHandle(STD_OUTPUT_HANDLE):지금 이 콘솔 창
    //SetConsoleCursorInfo:콘솔 커서 정보 설정
    system("mode con cols=80 lines=30");   // 콘솔 창 크기 설정
}

void snake_gotoxy(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };//x,y를 상자 안에 보관하기
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void snake_set_color(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    //콘솔의 색갈 설정해 줌
}
void snake_clear_screen(void) { system("cls"); }
MenuResult snake_show_main_menu(Difficulty *diff, int best){
    const char* diff_name[3]={"EASY","NORMAL","HARD"};
    int sel=0;   // 현재 선택된 메뉴 번호,처음은 0(첫번쨰)
    snake_clear_screen();//들어로면 화면을 한번 지우기
    snake_set_color(9);
    for(int x=18;x<=60;x++){
        snake_gotoxy(x,15);
        printf("=");
        snake_gotoxy(x,25);
        printf("=");
    }//좌우 칸 그리기
    for(int y=16;y<25;y++){
        snake_gotoxy(18,y);
        printf("|");
        snake_gotoxy(60,y);
        printf("|");
    }//상하 칸 그리기
    while(1){
        // 큰 제목 (ASCII 아트)
const char *art_snake[5] = {
        " ____  _   _    _    _  _______ ",
        "/ ___|| \\ | |  / \\  | |/ / ____|",
        "\\___ \\|  \\| | / _ \\ | ' /|  _|  ",
        " ___) | |\\  |/ ___ \\| . \\| |___ ",
        "|____/|_| \\_/_/   \\_\\_|\\_\\_____|"
    };
    const char *art_game[5] = {
        "  ____    _    __  __ _____ ",
        " / ___|  / \\  |  \\/  | ____|",
        "| |  _  / _ \\ | |\\/| |  _|  ",
        "| |_| |/ ___ \\| |  | | |___ ",
        " \\____/_/   \\_\\_|  |_|_____|"
    };
      for (int i = 0; i < 5; i++) {
        snake_set_color(10);                 // SNAKE: 연두색
        snake_gotoxy(9, 8 + i);
        printf("%s", art_snake[i]);
        snake_set_color(14);                 // GAME: 노란색
        snake_gotoxy(43, 8 + i);
        printf("%s", art_game[i]);
    }
        snake_set_color(12);
        snake_gotoxy(32,16);
        printf("최고 점수: %d", best);

        snake_set_color(sel==0?14:7);
        snake_gotoxy(20,19);
        printf(sel==0?">>":"  ");
        snake_gotoxy(22,19);
        printf("게임 시작");
        snake_set_color(sel==1?14:7);
        snake_gotoxy(20,21);
        printf(sel==1?">>":"  ");
        snake_gotoxy(22,21);
        printf("난이도 선택 ");
        for(int i=0;i<3;i++){
            snake_set_color(i==*diff?14:8);
            if(i==*diff){
                printf("[%s]",diff_name[i]);
            }
            else{
                printf("  %s  ",diff_name[i]);
            }
        }

        snake_set_color(sel==2?14:7);
        snake_gotoxy(20,23);
        printf(sel==2?">>":"  ");
        snake_gotoxy(22,23);
        printf("종료");
        int key=_getch();
        if(key==224){
            key=_getch();
            if(key==72) sel=(sel+3-1)%3;
            else if(key==80) sel=(sel+1)%3;
            if(sel==1){
            if(key==75) *diff=(*diff+3-1)%3;
            else if(key==77) *diff=(*diff+1)%3;}
        }
        else if(key==13){
            if(sel==0) return SNAKE_START;
            else if(sel==1){
                *diff=(*diff+1)%3;
            }
            else if(sel==2) return SNAKE_EXIT;
        }

    }
}