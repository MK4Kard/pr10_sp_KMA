#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;

volatile UINT inc;
volatile UINT fib;
volatile UINT fact;
int i[3];

void Increment() {
    while (true) {
        inc++;

        i[0]++;
    }
}

void Dou() {
    int j = 0;
    while (true) {
        j++;
    }
}

void Fibonacci() {
    int n = 1;
    while (true) {
        int m = fib;
        fib += n;
        n = fib;

        i[1]++;
    }
}

void Factorial() {
    while (true) {
        int n = rand();
        fact = 1;
        for (int i = n; i >= 1; i--) {
            fact *= i;
        }

        i[2]++;
    }
}


int main()
{
    setlocale(0, "rus");

    HANDLE hThread[3], hDou;
    DWORD IdThread[3], dwThreadPri[3], IdDou;

    hThread[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Increment, NULL, 0, &IdThread[0]);
    hThread[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Fibonacci, NULL, 0, &IdThread[1]);
    hThread[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Factorial, NULL, 0, &IdThread[2]);

    for (int i = 0; i < 3; i++) {
        if (hThread[i] == NULL) {
            return GetLastError();
        }
    }

    HANDLE ht = GetCurrentProcess();

    SetPriorityClass(ht, HIGH_PRIORITY_CLASS);

    SetThreadPriority(hThread[0], THREAD_PRIORITY_BELOW_NORMAL);
    SetThreadPriority(hThread[1], THREAD_PRIORITY_NORMAL);
    SetThreadPriority(hThread[2], THREAD_PRIORITY_LOWEST);

    while (true) {
        for (int j = 0; j < 3; j++) {
            char name[3][10]{ "increment", "fibonacci", "factorial" };
            cout << name[j] << " i=" << i[j] << ", приоритет - " << GetThreadPriority(hThread[j]) << endl;
        }

        cout << "У какого потока изменить приоритет: 1, 2, 3\n4 - запустить поток нагрузчик" << endl;

        if (_kbhit()) {
            bool th = true;
            bool pr = false;
            while (th) {
                int n = 4;
                switch (_getch()) {
                case '1':
                    n = 0;
                    th = false;
                    pr = true;
                    break;
                case '2':
                    n = 1;
                    th = false;
                    pr = true;
                    break;
                case '3':
                    n = 2;
                    th = false;
                    pr = true;
                    break;
                case '4':
                    hDou = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Dou, NULL, 0, &IdDou);
                    if (hDou == NULL) {
                        return GetLastError();
                    }
                    SetThreadPriority(hDou, THREAD_PRIORITY_TIME_CRITICAL);
                    SetProcessPriorityBoost(hDou, FALSE);
                    cout << "hDou, приоритет - " << GetThreadPriority(hDou) << endl;
                    Sleep(500);
                    SetThreadPriority(hDou, THREAD_PRIORITY_NORMAL);
                    cout << "hDou, приоритет - " << GetThreadPriority(hDou) << endl;

                    th = false;
                    break;
                default:
                    cout << "Поток не выбран\nВыберите ещё раз" << endl;
                    break;
                }

                while (pr) {
                    cout << "Какой приоритет поставить:\n"
                        "1 - выше обычного\n2 - ниже обычного\n"
                        "3 - наивысший\n4 - IDLE\n"
                        "5 - низкий\n6 - нормальный\n7 - критическое время" << endl;
                    switch (_getch()) {
                    case '1':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_ABOVE_NORMAL);
                        pr = false;
                        break;
                    case '2':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_BELOW_NORMAL);
                        pr = false;
                        break;
                    case '3':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_HIGHEST);
                        pr = false;
                        break;
                    case '4':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_IDLE);
                        pr = false;
                        break;
                    case '5':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_LOWEST);
                        pr = false;
                        break;
                    case '6':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_NORMAL);
                        pr = false;
                        break;
                    case '7':
                        SetThreadPriority(hThread[n], THREAD_PRIORITY_TIME_CRITICAL);
                        pr = false;
                        break;
                    }
                }
            }
        }

        Sleep(1000);
        system("cls");
    }

    return 0;
}
