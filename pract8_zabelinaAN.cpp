// pract8_zabelinaAN.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
using namespace std;
const int count_turtles = 10;
volatile int place[count_turtles] = { 0 };
volatile char track[50] = ".................................................";
volatile int finish = 0;
volatile int winner = 0;

DWORD WINAPI Add(LPVOID id) {
    int turtleId = (int)id;
    int pos = 0;
    srand((int)id + time(NULL));

    while (pos < 50) {
        int step = rand() % 3;
        int speed = rand() % 3000;

        if (pos >= 0 && pos < 50) {
            track[pos] = '.';
        }
        pos += step;
        if (pos >= 0 && pos < 50) {
            track[pos] = '0' + turtleId;
        }

        Sleep(speed);
    }
    finish++;
    if (finish == 1) winner = (int)id + 1;

    return 0;
}

int main()
{
    setlocale(0, "rus");
    HANDLE threads[count_turtles];
    DWORD threadIds[count_turtles];
    for (int i = 0; i < count_turtles; i++)
    {
        threads[i] = CreateThread(NULL, 0, Add, (void*)i, 0, &threadIds[i]);
    }

    while (finish != count_turtles)
    {
        system("cls");
        cout << "Гонка черепах!\n\n";
        for (int i = 0; i < 50; i++)
        {
            cout << track[i];
        }
        cout << endl;
        cout << "\nФинишировало: " << finish << " из " << count_turtles << endl;
        Sleep(100);
    }
    for (int i = 0; i < count_turtles; i++)
    {
        WaitForSingleObject(threads[i], INFINITE);

    }
    cout << "Победитель черепаха под номером:  " << winner << endl;

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
