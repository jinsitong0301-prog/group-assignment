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
