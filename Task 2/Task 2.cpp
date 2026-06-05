#include <windows.h>
#include <iostream>
#include <vector>

using namespace std;

volatile LONG callCount = 0;

DWORD WINAPI DummyThreadFunction(LPVOID lpParam) {
    Sleep(10);

    InterlockedIncrement(&callCount);
    return 0;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    cout << "=== Завдання 2 ===" << endl;

    int numThreads = 2; 

    while (true) {
        callCount = 0;

        vector<HANDLE> hThreads(numThreads);

        cout << "--------------------------------------------------------" << endl;
        cout << "Спроба створити та дочекатися " << numThreads << " потокiв" << endl;

        // Створення заданої кількості потоків
        for (int i = 0; i < numThreads; i++) {
            hThreads[i] = CreateThread(NULL, 0, DummyThreadFunction, NULL, 0, NULL);
        }

        // Чекаємо на їх завершення 
        DWORD waitResult = WaitForMultipleObjects(numThreads, hThreads.data(), TRUE, INFINITE);

        if (waitResult == WAIT_FAILED) {
            cout << "Помилка WaitForMultipleObjects! Код: " << GetLastError() << endl;
        }

        //Перевіряємо, чи співпадає кількість викликів
        int currentCount = callCount;
        cout << "Очiкувана кiлькiсть: " << numThreads << " | Фактична: " << currentCount << endl;

        for (int i = 0; i < numThreads; i++) {
            if (hThreads[i]) CloseHandle(hThreads[i]);
        }

        // Умова виходу з циклу
        if (currentCount != numThreads) {
            cout << "\nКiлькiсть викликiв не спiвпадає з кiлькiстю потокiв!" << endl;
            cout << "Вихiд з циклу." << endl;
            break;
        }

        cout << "Успiх. Всi потоки вiдпрацювали коректно.\n" << endl;

        // Збільшуємо кількість потоків у 2 рази
        numThreads *= 2;
    }

    cout << "\n=== Висновок ===" << endl;
    cout << "Системна функцiя WaitForMultipleObjects має жорстке обмеження." << endl;
    cout << "Вона може одночасно очiкувати максимум на " << MAXIMUM_WAIT_OBJECTS << " об'єкти." << endl;

    cout << "\nРоботу завершено." << endl;
    return 0;
}