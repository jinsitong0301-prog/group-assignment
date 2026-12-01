
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include "Minesweeper.h"

#define SIZE 8
#define MINE_COUNT 10
#define ID_RESTART 1001

int opened[SIZE][SIZE] = { 0 };
int map[SIZE][SIZE] = { 0 };
int flag[SIZE][SIZE] = { 0 };

int gameOver = 0;
int gameWon = 0;

void InitBoard(void);
void OpenCell(int row, int col);
void CheckWin(void);

LRESULT CALLBACK MinesweeperWndProc(HWND, UINT, WPARAM, LPARAM);


// 게임판 초기화 및 지뢰 배치
void InitBoard(void)
{
    int i, j;
    int r, c;
    int nr, nc;
    int count;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            map[i][j] = 0;
            opened[i][j] = 0;
            flag[i][j] = 0;
        }
    }

    gameOver = 0;
    gameWon = 0;

    // 지뢰 10개 무작위 배치
    count = 0;

    while (count < MINE_COUNT)
    {
        i = rand() % SIZE;
        j = rand() % SIZE;

        if (map[i][j] != -1)
        {
            map[i][j] = -1;
            count++;
        }
    }

    // 주변 지뢰 개수 계산
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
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

                    if (nr >= 0 && nr < SIZE &&
                        nc >= 0 && nc < SIZE)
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

    if (row < 0 || row >= SIZE ||
        col < 0 || col >= SIZE)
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

                if (nr >= 0 && nr < SIZE &&
                    nc >= 0 && nc < SIZE)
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

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (opened[i][j] == 1 && map[i][j] != -1)
                openedCount++;
        }
    }

    if (openedCount == SIZE * SIZE - MINE_COUNT)
    {
        gameOver = 1;
        gameWon = 1;
    }
}


// 게임 화면 처리
LRESULT CALLBACK MinesweeperWndProc(
    HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    int i, j;

    switch (message)
    {
    case WM_CREATE:

        // 다시 시작 버튼 생성
        CreateWindowW(
            L"BUTTON",
            L"다시 시작",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            50, 390,
            100, 30,
            hWnd,
            (HMENU)(INT_PTR)ID_RESTART,
            GetModuleHandleW(NULL),
            NULL
        );

        break;


    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc;
        HBRUSH brush;
        RECT rect;
        WCHAR text[10];

        hdc = BeginPaint(hWnd, &ps);

        SetBkMode(hdc, TRANSPARENT);

        // 게임 결과 표시
        if (gameOver == 1)
        {
            if (gameWon == 1)
            {
                SetTextColor(hdc, RGB(0, 150, 0));
                TextOutW(hdc, 50, 15, L"GAME CLEAR!", 11);
            }
            else
            {
                SetTextColor(hdc, RGB(200, 0, 0));
                TextOutW(hdc, 50, 15, L"GAME OVER", 9);
            }
        }

        for (i = 0; i < SIZE; i++)
        {
            for (j = 0; j < SIZE; j++)
            {
                rect.left = 50 + j * 40;
                rect.top = 50 + i * 40;
                rect.right = 90 + j * 40;
                rect.bottom = 90 + i * 40;

                // 칸 색상 설정
                if (opened[i][j] == 1 ||
                    (gameOver == 1 && gameWon == 0 && map[i][j] == -1))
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
                    (gameOver == 1 && gameWon == 0 && map[i][j] == -1))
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
                        62 + j * 40,
                        60 + i * 40,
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
                        62 + j * 40,
                        60 + i * 40,
                        L"F",
                        1
                    );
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

        if (gameOver == 1)
            break;

        x = LOWORD(lParam);
        y = HIWORD(lParam);

        if (x >= 50 && x < 370 &&
            y >= 50 && y < 370)
        {
            col = (x - 50) / 40;
            row = (y - 50) / 40;

            OpenCell(row, col);

            if (gameOver == 0)
                CheckWin();

            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;


    // 마우스 오른쪽 버튼: 깃발 표시
    case WM_RBUTTONDOWN:
    {
        int x, y;
        int row, col;

        if (gameOver == 1)
            break;

        x = LOWORD(lParam);
        y = HIWORD(lParam);

        if (x >= 50 && x < 370 &&
            y >= 50 && y < 370)
        {
            col = (x - 50) / 40;
            row = (y - 50) / 40;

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


    // 다시 시작 버튼 클릭
    case WM_COMMAND:

        if (LOWORD(wParam) == ID_RESTART)
        {
            InitBoard();

            // 게임 화면 새로 그리기
            InvalidateRect(hWnd, NULL, TRUE);
        }

        break;


    case WM_DESTROY:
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

    // 난수 초기화
    srand((unsigned int)time(NULL));

    // 게임판 초기화
    InitBoard();

    // 윈도우 클래스 설정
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

    // 윈도우 클래스 등록
    if (!RegisterClassW(&wc))
    {
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            return;
    }

    // 게임 창 생성
    hWnd = CreateWindowW(
        className,
        L"Minesweeper",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        430,
        500,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (hWnd == NULL)
        return;

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    // 메시지 처리
    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

