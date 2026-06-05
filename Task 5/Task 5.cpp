#include <windows.h>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int NUM_PHILOSOPHERS = 5;
HANDLE forks[NUM_PHILOSOPHERS]; // Масив м'ютексів

DWORD WINAPI PhilosopherFunc(LPVOID lpParam) {
    int id = *(int*)lpParam;

    // Визначаємо індекси лівої та правої виделки для поточного філософа
    int leftFork = id;
    int rightFork = (id + 1) % NUM_PHILOSOPHERS;

    HANDLE myForks[2] = { forks[leftFork], forks[rightFork] };

    // Кожен філософ виконує цикл 3 рази
    for (int i = 0; i < 3; ++i) {
        cout << "[Фiлософ " << id << "] думає..." << endl;
        Sleep(150);

        WaitForMultipleObjects(2, myForks, TRUE, INFINITE);

        cout << "  -> [Фiлософ " << id << "] бере лiву виделку (" << leftFork << ")" << endl;
        cout << "  -> [Фiлософ " << id << "] бере праву виделку (" << rightFork << ")" << endl;

        cout << "    => [Фiлософ " << id << "] обiдає!" << endl;
        Sleep(200);

        cout << "  <- [Фiлософ " << id << "] кладе лiву виделку (" << leftFork << ")" << endl;
        ReleaseMutex(myForks[0]);

        cout << "  <- [Фiлософ " << id << "] кладе праву виделку (" << rightFork << ")" << endl;
        ReleaseMutex(myForks[1]);

        cout << "[Фiлософ " << id << "] закiнчив цикл #" << i + 1 << " i знову думає.\n" << endl;
    }
    return 0;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    cout << "=== Завдання 5 ===" << endl;

    for (int i = 0; i < NUM_PHILOSOPHERS; ++i) {
        forks[i] = CreateMutex(NULL, FALSE, NULL);
    }

    HANDLE hPhilosophers[NUM_PHILOSOPHERS];
    int philIDs[NUM_PHILOSOPHERS];

    // Створення потоків філософів
    for (int i = 0; i < NUM_PHILOSOPHERS; ++i) {
        philIDs[i] = i;
        hPhilosophers[i] = CreateThread(NULL, 0, PhilosopherFunc, &philIDs[i], 0, NULL);
    }

    // Головний потік чекає завершення всіх обідів
    WaitForMultipleObjects(NUM_PHILOSOPHERS, hPhilosophers, TRUE, INFINITE);

    for (int i = 0; i < NUM_PHILOSOPHERS; ++i) {
        CloseHandle(hPhilosophers[i]);
        CloseHandle(forks[i]);
    }

    cout << "\n=== Всi фiлософи ситi. Роботу успiшно завершено без блокувань! ===" << endl;
    return 0;
}