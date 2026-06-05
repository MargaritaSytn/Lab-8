#include <windows.h>
#include <iostream>
#include <queue>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

// Спільні ресурси
queue<string> fileQueue;         // Стандартна черга для імен файлів
CRITICAL_SECTION csQueue;        // Cекція для захисту черги
HANDLE hSemaphore;               // Семафор-лічильник для споживачів
bool bProducersDone = false;     // Прапорець завершення роботи виробників

// Функція потоку-виробника
DWORD WINAPI ProducerFunc(LPVOID lpParam) {
    int id = *(int*)lpParam;

    for (int i = 1; i <= 3; ++i) {
        string filename = "file_prod" + to_string(id) + "_" + to_string(i) + ".txt";
        ofstream out(filename);
        out << "Привiт! Це повiдомлення #" << i << " вiд Виробника " << id;
        out.close();

        EnterCriticalSection(&csQueue);
        fileQueue.push(filename);
        cout << "[Виробник " << id << "] створив i додав у чергу файл: " << filename << endl;
        LeaveCriticalSection(&csQueue);

        ReleaseSemaphore(hSemaphore, 1, NULL);

        Sleep(100);
    }
    return 0;
}

DWORD WINAPI ConsumerFunc(LPVOID lpParam) {
    int id = *(int*)lpParam;

    while (true) {
        DWORD waitResult = WaitForSingleObject(hSemaphore, 500);

        if (waitResult == WAIT_OBJECT_0) {
            string filename = "";

            EnterCriticalSection(&csQueue);
            if (!fileQueue.empty()) {
                filename = fileQueue.front();
                fileQueue.pop();
            }
            LeaveCriticalSection(&csQueue);

            if (!filename.empty()) {
                ifstream in(filename);
                string content;
                getline(in, content);
                in.close();

                cout << "   -> [Споживач " << id << "] прочитав " << filename << ". Вмiст: '" << content << "'" << endl;
            }
        }
        else if (bProducersDone) {
            break;
        }
    }
    return 0;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    cout << "=== Завдання 3 ===" << endl;

    InitializeCriticalSection(&csQueue);
    hSemaphore = CreateSemaphore(NULL, 0, 100, NULL);

    const int NUM_PRODUCERS = 2;
    const int NUM_CONSUMERS = 3;
    HANDLE hProducers[NUM_PRODUCERS];
    HANDLE hConsumers[NUM_CONSUMERS];
    int prodIDs[NUM_PRODUCERS] = { 1, 2 };
    int consIDs[NUM_CONSUMERS] = { 1, 2, 3 };

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        hConsumers[i] = CreateThread(NULL, 0, ConsumerFunc, &consIDs[i], 0, NULL);
    }

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        hProducers[i] = CreateThread(NULL, 0, ProducerFunc, &prodIDs[i], 0, NULL);
    }

    WaitForMultipleObjects(NUM_PRODUCERS, hProducers, TRUE, INFINITE);
    bProducersDone = true; 

    WaitForMultipleObjects(NUM_CONSUMERS, hConsumers, TRUE, INFINITE);

    // Очищення ресурсів
    for (int i = 0; i < NUM_PRODUCERS; i++) CloseHandle(hProducers[i]);
    for (int i = 0; i < NUM_CONSUMERS; i++) CloseHandle(hConsumers[i]);
    DeleteCriticalSection(&csQueue);
    CloseHandle(hSemaphore);

    cout << "\nРоботу всiх потокiв успiшно завершено." << endl;
    return 0;
}