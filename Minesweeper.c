#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include "Minesweeper.h"

#define MAX_ROWS 16
#define MAX_COLS 30
#define CELL_SIZE 30

#define BOARD_X 30
#define BOARD_Y 80

#define ID_BEGINNER 1001
#define ID_INTERMEDIATE 1002
#define ID_EXPERT 1003
#define ID_RESTART 1004
#define ID_PAUSE 1005
#define ID_MAINMENU 1006

#define TIMER_ID 1

int map[MAX_ROWS][MAX_COLS] = { 0 };
int opened[MAX_ROWS][MAX_COLS] = { 0 };
int flag[MAX_ROWS][MAX_COLS] = { 0 };

int rows = 0;
int cols = 0;
int mineCount = 0;

int gameOver = 0;
int gameWon = 0;
int boardStarted = 0;

// 시간 측정 변수
DWORD startTick = 0;
int elapsedSeconds = 0;
int timerStarted = 0;

// 일시정지 변수
int gamePaused = 0;
DWORD pauseTick = 0;

// 최고 기록 변수
// 0: 초급, 1: 중급, 2: 고급
int bestTimes[3] = { -1, -1, -1 };

void InitBoard(void);
void OpenCell(int row, int col);
void CheckWin(void);
void ResizeGameWindow(HWND hWnd);
void ResetGameTimer(HWND hWnd);
void StopGameTimer(HWND hWnd);
void LoadBestRecord(void);
void SaveBestRecord(void);
void CheckBestRecord(HWND hWnd);

LRESULT CALLBACK MinesweeperWndProc(
    HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);


// 시간 초기화
void ResetGameTimer(HWND hWnd)
{
    if (timerStarted == 1)
    {
        KillTimer(hWnd, TIMER_ID);
    }

    startTick = 0;
    elapsedSeconds = 0;
    timerStarted = 0;

    gamePaused = 0;
    pauseTick = 0;

    SetWindowTextW(GetDlgItem(hWnd, ID_PAUSE), L"일시정지");
}


// 시간 측정 종료
void StopGameTimer(HWND hWnd)
{
    if (timerStarted == 1)
    {
        elapsedSeconds =
            (int)((GetTickCount() - startTick) / 1000);

        KillTimer(hWnd, TIMER_ID);

        timerStarted = 0;
    }

    gamePaused = 0;

    SetWindowTextW(GetDlgItem(hWnd, ID_PAUSE), L"일시정지");
}


// 최고 기록 불러오기
void LoadBestRecord(void)
{
    FILE* fp;

    fp = fopen("record.txt", "r");

    if (fp == NULL)
        return;

    fscanf(fp, "%d %d %d",
        &bestTimes[0],
        &bestTimes[1],
        &bestTimes[2]);

    fclose(fp);
}


// 최고 기록 저장하기
void SaveBestRecord(void)
{
    FILE* fp;

    fp = fopen("record.txt", "w");

    if (fp == NULL)
        return;

    fprintf(fp, "%d %d %d",
        bestTimes[0],
        bestTimes[1],
        bestTimes[2]);

    fclose(fp);
}


// 새로운 최고 기록 확인
void CheckBestRecord(HWND hWnd)
{
    int index = -1;

    if (rows == 9)
        index = 0;
    else if (rows == 16 && cols == 16)
        index = 1;
    else if (rows == 16 && cols == 30)
        index = 2;

    if (index == -1)
        return;

    if (bestTimes[index] == -1 ||
        elapsedSeconds < bestTimes[index])
    {
        bestTimes[index] = elapsedSeconds;

        SaveBestRecord();

        MessageBoxW(
            hWnd,
            L"축하합니다! 새로운 최고 기록입니다!",
            L"최고 기록 달성",
            MB_OK | MB_ICONINFORMATION
        );
    }
}


// 게임판 초기화
void InitBoard(void)
{
    int i, j;
    int r, c;
    int nr, nc;
    int count;

    for (i = 0; i < MAX_ROWS; i++)
    {
        for (j = 0; j < MAX_COLS; j++)
        {
            map[i][j] = 0;
            opened[i][j] = 0;
            flag[i][j] = 0;
        }
    }

    gameOver = 0;
    gameWon = 0;

    count = 0;

    // 지뢰 배치
    while (count < mineCount)
    {
        i = rand() % rows;
        j = rand() % cols;

        if (map[i][j] != -1)
        {
            map[i][j] = -1;
            count++;
        }
    }

    // 주변 지뢰 개수 계산
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            if (map[i][j] == -1)
                continue;

            count = 0;

            for (r = -1; r <= 1; r++)
            {
                for (c = -1; c <= 1; c++)
                {
                    nr = i + r;
                    nc = j + c;

                    if (nr >= 0 && nr < rows &&
                        nc >= 0 && nc < cols)
                    {
                        if (map[nr][nc] == -1)
                            count++;
                    }
                }
            }

            map[i][j] = count;
        }
    }
}


// 빈칸 자동 열기
void OpenCell(int row, int col)
{
    int r, c;
    int nr, nc;

    if (row < 0 || row >= rows ||
        col < 0 || col >= cols)
        return;

    if (opened[row][col] == 1 || flag[row][col] == 1)
        return;

    // 지뢰를 클릭하면 게임 오버
    if (map[row][col] == -1)
    {
        opened[row][col] = 1;
        gameOver = 1;
        gameWon = 0;
        return;
    }

    opened[row][col] = 1;

    // 주변에 지뢰가 없는 경우 자동으로 열기
    if (map[row][col] == 0)
    {
        for (r = -1; r <= 1; r++)
        {
            for (c = -1; c <= 1; c++)
            {
                if (r == 0 && c == 0)
                    continue;

                nr = row + r;
                nc = col + c;

                if (nr >= 0 && nr < rows &&
                    nc >= 0 && nc < cols)
                {
                    OpenCell(nr, nc);
                }
            }
        }
    }
}


// 승리 판정
void CheckWin(void)
{
    int i, j;
    int openedCount = 0;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            if (opened[i][j] == 1 && map[i][j] != -1)
                openedCount++;
        }
    }

    if (openedCount == rows * cols - mineCount)
    {
        gameOver = 1;
        gameWon = 1;
    }
}


// 난이도에 따라 창 크기 변경
void ResizeGameWindow(HWND hWnd)
{
    RECT rect;
    DWORD style;

    int clientWidth;
    int clientHeight;

    clientWidth = cols * CELL_SIZE + 60;
    clientHeight = rows * CELL_SIZE + 120;

    // 상단 버튼이 모두 보이도록 최소 너비 확보
    if (clientWidth < 570)
        clientWidth = 570;

    SetRect(&rect, 0, 0, clientWidth, clientHeight);

    style = (DWORD)GetWindowLongPtrW(hWnd, GWL_STYLE);

    AdjustWindowRect(&rect, style, FALSE);

    SetWindowPos(
        hWnd,
        NULL,
        0,
        0,
        rect.right - rect.left,
        rect.bottom - rect.top,
        SWP_NOMOVE | SWP_NOZORDER
    );
}


// 게임 화면 처리
LRESULT CALLBACK MinesweeperWndProc(
    HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    int i, j;

    switch (message)
    {
    case WM_CREATE:

        CreateWindowW(
            L"BUTTON", L"초급",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            30, 20, 70, 30,
            hWnd, (HMENU)(INT_PTR)ID_BEGINNER,
            GetModuleHandleW(NULL), NULL
        );

        CreateWindowW(
            L"BUTTON", L"중급",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            110, 20, 70, 30,
            hWnd, (HMENU)(INT_PTR)ID_INTERMEDIATE,
            GetModuleHandleW(NULL), NULL
        );

        CreateWindowW(
            L"BUTTON", L"고급",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            190, 20, 70, 30,
            hWnd, (HMENU)(INT_PTR)ID_EXPERT,
            GetModuleHandleW(NULL), NULL
        );

        CreateWindowW(
            L"BUTTON", L"다시 시작",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            280, 20, 90, 30,
            hWnd, (HMENU)(INT_PTR)ID_RESTART,
            GetModuleHandleW(NULL), NULL
        );

        // 일시정지 버튼
        CreateWindowW(
            L"BUTTON", L"일시정지",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            380, 20, 80, 30,
            hWnd, (HMENU)(INT_PTR)ID_PAUSE,
            GetModuleHandleW(NULL), NULL
        );

        // 메인 메뉴로 돌아가기 버튼
        CreateWindowW(
            L"BUTTON", L"메인 메뉴",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            470, 20, 90, 30,
            hWnd, (HMENU)(INT_PTR)ID_MAINMENU,
            GetModuleHandleW(NULL), NULL
        );

        break;


    case WM_COMMAND:

        // 초급 선택
        if (LOWORD(wParam) == ID_BEGINNER)
        {
            rows = 9;
            cols = 9;
            mineCount = 10;

            boardStarted = 1;

            ResetGameTimer(hWnd);
            InitBoard();
            ResizeGameWindow(hWnd);
            InvalidateRect(hWnd, NULL, TRUE);
        }

        // 중급 선택
        else if (LOWORD(wParam) == ID_INTERMEDIATE)
        {
            rows = 16;
            cols = 16;
            mineCount = 40;

            boardStarted = 1;

            ResetGameTimer(hWnd);
            InitBoard();
            ResizeGameWindow(hWnd);
            InvalidateRect(hWnd, NULL, TRUE);
        }

        // 고급 선택
        else if (LOWORD(wParam) == ID_EXPERT)
        {
            rows = 16;
            cols = 30;
            mineCount = 99;

            boardStarted = 1;

            ResetGameTimer(hWnd);
            InitBoard();
            ResizeGameWindow(hWnd);
            InvalidateRect(hWnd, NULL, TRUE);
        }

        // 다시 시작
        else if (LOWORD(wParam) == ID_RESTART)
        {
            if (boardStarted == 1)
            {
                ResetGameTimer(hWnd);
                InitBoard();
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }

        // 메인 메뉴로 돌아가기
        else if (LOWORD(wParam) == ID_MAINMENU)
        {
            // 실행 중인 타이머를 정리하고 지뢰찾기 창 종료
            KillTimer(hWnd, TIMER_ID);
            timerStarted = 0;
            gamePaused = 0;

            // WM_DESTROY가 호출되면서 메시지 루프가 종료됨
            // Minesweeper()가 반환되면 main.c의 게임 선택 메뉴로 복귀
            DestroyWindow(hWnd);
        }

        // 일시정지 및 재개
        else if (LOWORD(wParam) == ID_PAUSE)
        {
            if (boardStarted == 1 && gameOver == 0)
            {
                if (gamePaused == 0)
                {
                    // 일시정지
                    if (timerStarted == 1)
                    {
                        elapsedSeconds =
                            (int)((GetTickCount() - startTick) / 1000);

                        KillTimer(hWnd, TIMER_ID);
                    }

                    gamePaused = 1;
                    pauseTick = GetTickCount();

                    SetWindowTextW(
                        GetDlgItem(hWnd, ID_PAUSE),
                        L"계속하기"
                    );
                }
                else
                {
                    // 게임 재개
                    if (timerStarted == 1)
                    {
                        startTick += GetTickCount() - pauseTick;

                        SetTimer(hWnd, TIMER_ID, 1000, NULL);
                    }

                    gamePaused = 0;

                    SetWindowTextW(
                        GetDlgItem(hWnd, ID_PAUSE),
                        L"일시정지"
                    );
                }

                InvalidateRect(hWnd, NULL, TRUE);
            }
        }

        break;


    case WM_TIMER:

        if (wParam == TIMER_ID &&
            timerStarted == 1 &&
            gamePaused == 0)
        {
            InvalidateRect(hWnd, NULL, TRUE);
        }

        break;


    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc;
        HBRUSH brush;
        RECT rect;
        WCHAR text[30];

        int displaySeconds;
        int minutes;
        int seconds;
        int flagCount;
        int remainingMines;

        hdc = BeginPaint(hWnd, &ps);

        SetBkMode(hdc, TRANSPARENT);

        // 시간 표시
        displaySeconds = elapsedSeconds;

        if (timerStarted == 1 && gamePaused == 0)
        {
            displaySeconds =
                (int)((GetTickCount() - startTick) / 1000);
        }

        minutes = displaySeconds / 60;
        seconds = displaySeconds % 60;

        SetTextColor(hdc, RGB(0, 0, 0));

        wsprintfW(
            text,
            L"시간: %02d:%02d",
            minutes,
            seconds
        );

        TextOutW(hdc, 30, 60, text, lstrlenW(text));

        // 난이도 선택 전 안내
        if (boardStarted == 0)
        {
            TextOutW(
                hdc, 30, 100,
                L"난이도를 선택하세요.",
                11
            );
        }
        else
        {
            // 현재 표시된 깃발 개수 계산
            flagCount = 0;

            for (i = 0; i < rows; i++)
            {
                for (j = 0; j < cols; j++)
                {
                    if (flag[i][j] == 1)
                        flagCount++;
                }
            }

            // 남은 지뢰 개수 = 전체 지뢰 개수 - 깃발 개수
            remainingMines = mineCount - flagCount;

            wsprintfW(
                text,
                L"남은 지뢰: %d",
                remainingMines
            );

            SetTextColor(hdc, RGB(0, 0, 0));
            TextOutW(hdc, 300, 60, text, lstrlenW(text));

            // 게임 결과 표시
            if (gameOver == 1)
            {
                if (gameWon == 1)
                {
                    SetTextColor(hdc, RGB(0, 150, 0));
                    TextOutW(hdc, 180, 60, L"GAME CLEAR!", 11);
                }
                else
                {
                    SetTextColor(hdc, RGB(200, 0, 0));
                    TextOutW(hdc, 180, 60, L"GAME OVER", 9);
                }
            }
            else if (gamePaused == 1)
            {
                SetTextColor(hdc, RGB(0, 0, 200));
                TextOutW(hdc, 180, 60, L"PAUSED", 6);
            }

            // 게임판 출력
            for (i = 0; i < rows; i++)
            {
                for (j = 0; j < cols; j++)
                {
                    rect.left = BOARD_X + j * CELL_SIZE;
                    rect.top = BOARD_Y + i * CELL_SIZE;
                    rect.right = rect.left + CELL_SIZE;
                    rect.bottom = rect.top + CELL_SIZE;

                    // 칸 색상
                    if (opened[i][j] == 1 ||
                        (gameOver == 1 &&
                         gameWon == 0 &&
                         map[i][j] == -1))
                    {
                        if (map[i][j] == -1)
                            brush = CreateSolidBrush(RGB(255, 100, 100));
                        else
                            brush = CreateSolidBrush(RGB(180, 180, 180));
                    }
                    else
                    {
                        brush = CreateSolidBrush(RGB(240, 240, 240));
                    }

                    FillRect(hdc, &rect, brush);
                    DeleteObject(brush);

                    FrameRect(
                        hdc,
                        &rect,
                        (HBRUSH)GetStockObject(BLACK_BRUSH)
                    );

                    // 열린 칸 내용 표시
                    if (opened[i][j] == 1 ||
                        (gameOver == 1 &&
                         gameWon == 0 &&
                         map[i][j] == -1))
                    {
                        if (map[i][j] == -1)
                        {
                            lstrcpyW(text, L"*");
                            SetTextColor(hdc, RGB(200, 0, 0));
                        }
                        else
                        {
                            wsprintfW(text, L"%d", map[i][j]);
                            SetTextColor(hdc, RGB(0, 0, 200));
                        }

                        TextOutW(
                            hdc,
                            rect.left + 10,
                            rect.top + 7,
                            text,
                            lstrlenW(text)
                        );
                    }

                    // 깃발 표시
                    else if (flag[i][j] == 1)
                    {
                        SetTextColor(hdc, RGB(200, 0, 0));

                        TextOutW(
                            hdc,
                            rect.left + 10,
                            rect.top + 7,
                            L"F",
                            1
                        );
                    }
                }
            }
        }

        EndPaint(hWnd, &ps);
    }
    break;


    // 마우스 왼쪽 버튼: 칸 열기
    case WM_LBUTTONDOWN:
    {
        int x, y;
        int row, col;

        if (boardStarted == 0 ||
            gameOver == 1 ||
            gamePaused == 1)
            break;

        x = LOWORD(lParam);
        y = HIWORD(lParam);

        if (x >= BOARD_X &&
            x < BOARD_X + cols * CELL_SIZE &&
            y >= BOARD_Y &&
            y < BOARD_Y + rows * CELL_SIZE)
        {
            col = (x - BOARD_X) / CELL_SIZE;
            row = (y - BOARD_Y) / CELL_SIZE;

            // 첫 번째 유효한 칸 클릭 시 시간 시작
            if (timerStarted == 0 &&
                opened[row][col] == 0 &&
                flag[row][col] == 0)
            {
                startTick = GetTickCount();
                timerStarted = 1;

                SetTimer(hWnd, TIMER_ID, 1000, NULL);
            }

            OpenCell(row, col);

            if (gameOver == 0)
                CheckWin();

            // 승리 또는 패배 시 시간 정지
            if (gameOver == 1)
            {
                StopGameTimer(hWnd);

                // 승리했을 때만 최고 기록 확인
                if (gameWon == 1)
                    CheckBestRecord(hWnd);
            }

            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;


    // 마우스 오른쪽 버튼: 깃발 표시
    case WM_RBUTTONDOWN:
    {
        int x, y;
        int row, col;

        if (boardStarted == 0 ||
            gameOver == 1 ||
            gamePaused == 1)
            break;

        x = LOWORD(lParam);
        y = HIWORD(lParam);

        if (x >= BOARD_X &&
            x < BOARD_X + cols * CELL_SIZE &&
            y >= BOARD_Y &&
            y < BOARD_Y + rows * CELL_SIZE)
        {
            col = (x - BOARD_X) / CELL_SIZE;
            row = (y - BOARD_Y) / CELL_SIZE;

            if (opened[row][col] == 0)
            {
                if (flag[row][col] == 0)
                    flag[row][col] = 1;
                else
                    flag[row][col] = 0;
            }

            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;


    case WM_DESTROY:

        KillTimer(hWnd, TIMER_ID);
        timerStarted = 0;
        gamePaused = 0;

        PostQuitMessage(0);

        break;


    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }

    return 0;
}


// 지뢰찾기 게임 실행 함수
void Minesweeper(void)
{
    HINSTANCE hInstance;
    WNDCLASSW wc;
    HWND hWnd;
    MSG msg;

    const WCHAR className[] = L"MinesweeperWindow";

    hInstance = GetModuleHandleW(NULL);

    srand((unsigned int)time(NULL));

    // 최고 기록 불러오기
    LoadBestRecord();

    rows = 0;
    cols = 0;
    mineCount = 0;

    boardStarted = 0;
    gameOver = 0;
    gameWon = 0;

    // 시간 초기화
    startTick = 0;
    elapsedSeconds = 0;
    timerStarted = 0;

    // 일시정지 초기화
    gamePaused = 0;
    pauseTick = 0;

    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MinesweeperWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconA(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = className;

    if (!RegisterClassW(&wc))
    {
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            return;
    }

    hWnd = CreateWindowW(
        className,
        L"Minesweeper",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        590,
        250,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (hWnd == NULL)
        return;

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}
