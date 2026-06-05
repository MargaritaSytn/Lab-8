#include <windows.h>
#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Ukrainian");
    cout << "=== Завдання на найвищу оцiнку ===" << endl;

    // Створюємо таймер
    HANDLE hTimer = CreateWaitableTimer(NULL, FALSE, NULL);
    if (!hTimer) {
        cout << "Помилка створення таймера!" << endl;
        return 1;
    }

    // Встановлюємо час. 
    LARGE_INTEGER liDueTime;
    liDueTime.QuadPart = -10000000LL;

    // Період 3 секунди
    LONG lPeriod = 3000;

    if (!SetWaitableTimer(hTimer, &liDueTime, lPeriod, NULL, NULL, 0)) {
        cout << "Помилка встановлення розкладу таймера!" << endl;
        return 1;
    }

    cout << "Таймер встановлено. Програма 6 буде запускатися кожнi 3 секунди." << endl;

    for (int i = 1; i <= 3; ++i) {
        cout << "\nЧекаємо на сигнал таймера..." << endl;
        WaitForSingleObject(hTimer, INFINITE);
        cout << "Спрацював таймер! Запуск екземпляра #" << i << endl;

        STARTUPINFOW si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));

        wchar_t cmd[] = L"Task 6.exe";

        if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            cout << "Програму 6 запущено (PID: " << pi.dwProcessId << ")" << endl;
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }
        else {
            cout << "Помилка запуску. Переконайтеся, що Task 6.exe знаходиться у цiй папцi!" << endl;
        }
    }

    CloseHandle(hTimer);
    cout << "\n=== Запланованi запуски успiшно виконанi ===" << endl;

    system("pause");
    return 0;
}