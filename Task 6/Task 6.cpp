#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Глобальний лічильник викликів потокової функції
volatile LONG threadCallCount = 0;

// Функція для запису в файл тільки в режимі debug
void DebugLog(const string& message) {
#ifdef _DEBUG
    // Використовуємо іменований м'ютекс для міжпроцесної синхронізації
    HANDLE hLogMutex = CreateMutexW(NULL, FALSE, L"Global\\Task 6_LogMutex");

    // Чекаємо доступу до файлу серед усіх запущених процесів
    WaitForSingleObject(hLogMutex, INFINITE);

    ofstream logFile("debug_log.txt", ios::app);
    if (logFile.is_open()) {
        logFile << message << endl;
        logFile.close();
    }

    ReleaseMutex(hLogMutex);
    CloseHandle(hLogMutex);
#endif
}

// Потокова функція, яка буде виконуватися у кожному створеному потоці
DWORD WINAPI MyThreadFunction(LPVOID lpParam) {
    int threadID = *(int*)lpParam;

    // Атомарно збільшуємо лічильник викликів
    InterlockedIncrement(&threadCallCount);

    string startMsg = "Потiк " + to_string(threadID) + " почав роботу.";
    DebugLog(startMsg);

    volatile int dummy = 0;
    for (int i = 0; i < 50000000; ++i) {
        dummy++;
    }

    string endMsg = "Потiк " + to_string(threadID) + " завершив роботу.";
    DebugLog(endMsg);

    return 0;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    cout << "=== Завдання 1 ===" << endl;

    // Створюємо лог файл при новому запуску 
#ifdef _DEBUG
    // Використовуємо м'ютекс і тут, щоб створення/відкриття файлу при старті теж було безпечним
    HANDLE hLogMutex = CreateMutexW(NULL, FALSE, L"Global\\Task6_LogMutex");
    WaitForSingleObject(hLogMutex, INFINITE);

    ofstream logFile("debug_log.txt", ios::app);
    logFile.close();

    ReleaseMutex(hLogMutex);
    CloseHandle(hLogMutex);

    cout << "Режим вiдлагодження увiмкнено. Логування у файл працює." << endl;
#else
    cout << "Режим релiзу. Логування у файл вимкнено." << endl;
#endif

    const int NUM_THREADS = 10;
    HANDLE hThreads[NUM_THREADS];
    int threadArgs[NUM_THREADS];
     
    // Створення 10 потоків
    for (int i = 0; i < NUM_THREADS; ++i) {
        threadArgs[i] = i + 1;
        hThreads[i] = CreateThread(
            NULL,                   // Атрибути безпеки
            0,                      // Розмір стеку за замовчуванням
            MyThreadFunction,       // Потокова функція
            &threadArgs[i],         // Параметри потоку
            0,                      // Прапорці 
            NULL                    // Ідентифікатор потоку
        );

        if (hThreads[i] == NULL) {
            cerr << "Помилка створення потоку " << i + 1 << endl;
        }
        else {
            cout << "Потiк " << i + 1 << " успiшно створено." << endl;
        }
    }

    cout << "\nОчiкуємо завершення хоча б одного потоку..." << endl;
    DWORD waitResult = WaitForMultipleObjects(NUM_THREADS, hThreads, FALSE, INFINITE);

    if (waitResult >= WAIT_OBJECT_0 && waitResult < WAIT_OBJECT_0 + NUM_THREADS) {
        int finishedThreadIndex = waitResult - WAIT_OBJECT_0;
        cout << "Першим завершився потiк з iндексом масиву " << finishedThreadIndex << "!" << endl;
    }

    cout << "\nПотокова функцiя була викликана разiв: " << threadCallCount << endl;

    cout << "Очiкуємо завершення iнших потокiв" << endl;
    WaitForMultipleObjects(NUM_THREADS, hThreads, TRUE, INFINITE);
    cout << "Всi потоки остаточно завершили роботу." << endl;

    for (int i = 0; i < NUM_THREADS; ++i) {
        CloseHandle(hThreads[i]);
    }

    cout << "=== Роботу завершено ===" << endl;
    return 0;
}