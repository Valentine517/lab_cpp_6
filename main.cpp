#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Максимальний розмір масиву згідно з рекомендаціями методичних вказівок (2..50)
const int N = 50;

// --- ДОПОМІЖНІ ФУНКЦІЇ ДЛЯ БЕЗПЕЧНОГО ВВЕДЕННЯ ---

// Функція для введення коректного цілого числа в межах [min_val; max_val]
int input_size(const string& prompt, int min_val, int max_val) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        // Перевірка на помилку типу даних або вихід за допустимі межі
        if (cin.fail() || value < min_val || value > max_val) {
            cin.clear(); // Скидання прапорця помилки потоку
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищення буфера вводу
            cout << "Error! Please enter an integer between " << min_val << " and " << max_val << "!" << endl;
        }
        else {
            return value;
        }
    }
}

// Функція для введення коректного цілого числа (для меню та масиву Array92)
int input_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Please enter a valid integer!" << endl;
        }
        else {
            return value;
        }
    }
}

// Функція для введення коректного дійсного числа (для масиву Array29)
double input_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Please enter a valid floating-point number!" << endl;
        }
        else {
            return value;
        }
    }
}

// --- ФУНКЦІЇ ВВЕДЕННЯ ТА ВИВЕДЕННЯ МАСИВІВ З ПАРАМЕТРАМИ ---

// Введення масиву дійсних чисел з консолі (для Завдання 1)
void input_array_double(double in_arr[N], int& in_n) {
    in_n = input_size("Count of elements (2..50): ", 2, N);
    for (int i = 0; i < in_n; i++) {
        // Нумерація елементів для користувача починається з 1 (A1, A2, ...)
        in_arr[i] = input_double("Element A[" + to_string(i + 1) + "]: ");
    }
}

// Введення масиву цілих чисел з консолі (для Завдання 2)
void input_array_int(int in_arr[N], int& in_n) {
    in_n = input_size("Count of elements (2..50): ", 2, N);
    for (int i = 0; i < in_n; i++) {
        in_arr[i] = input_int("Element A[" + to_string(i + 1) + "]: ");
    }
}

// Шаблонна функція виведення масиву в рядок у порядку зростання індексів
template <typename T>
void output_array(const T out_arr[N], const int out_n) {
    if (out_n == 0) {
        cout << "Array is empty." << endl;
        return;
    }
    for (int i = 0; i < out_n; i++) {
        cout << out_arr[i] << " ";
    }
    cout << endl;
}

// --- ФУНКЦІЇ ОБРОБКИ ТА ПЕРЕТВОРЕННЯ МАСИВІВ З ПАРАМЕТРАМИ ---

// Завдання 1 (Array29): пошук максимального елемента серед елементів з непарними номерами (A1, A3, A5...)
double find_max_odd_positions(const double arr[N], const int n) {
    // Початкове значення максимуму — перший елемент масиву (номер 1, індекс 0)
    double max_val = arr[0];

    // Непарним порядковим номерам (1, 3, 5...) у C++ відповідають парні індекси (0, 2, 4...)
    for (int i = 2; i < n; i += 2) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    return max_val;
}

// Завдання 2 (Array92): видалення всіх непарних чисел з масиву (без використання допоміжного масиву)
void remove_odd_numbers(int arr[N], int& n) {
    int new_n = 0; // Індекс для запису парних елементів та новий розмір масиву

    for (int i = 0; i < n; i++) {
        // Якщо число парне — переносимо його на нову позицію
        if (arr[i] % 2 == 0) {
            arr[new_n] = arr[i];
            new_n++;
        }
    }
    n = new_n; // Оновлюємо фактичний розмір масиву
}

// --- ОКРЕМІ ФУНКЦІЇ ЗАВДАНЬ БЕЗ ПАРАМЕТРІВ (ЗГІДНО З ЗАВДАННЯМ 3) ---

// Дано масив A розміру N.
// Знайти максимальний елемент з його елементів з непарними номерами: A1, A3, A5, ....
void task_array_29() {
    cout << "\n--- Task 1 (Array29) ---" << endl;
    double array[N];   // Одновимірний масив дійсних чисел
    int n;             // Фактичний розмір масиву
    double max_result; // Максимальний елемент з непарним номером

    // 1. Введення масиву
    input_array_double(array, n);

    // 2. Виведення всього масиву в рядок у порядку зростання індексів
    cout << "Array elements: " << endl;
    output_array(array, n);

    // 3. Підрахунок та виведення результату
    max_result = find_max_odd_positions(array, n);
    cout << "Max element at odd positions (A1, A3, A5...): " << max_result << endl;
}

// Дан цілочисельний масив розміру N.
// Видалити з масиву всі непарні числа і вивести розмір отриманого масиву і його вміст.
void task_array_92() {
    cout << "\n--- Task 2 (Array92) ---" << endl;
    int array[N]; // Одновимірний цілочисельний масив
    int n;        // Фактичний розмір масиву

    // 1. Введення масиву
    input_array_int(array, n);

    // 2. Виведення початкового масиву
    cout << "Initial array elements: " << endl;
    output_array(array, n);

    // 3. Перетворення масиву (видалення непарних чисел)
    remove_odd_numbers(array, n);

    // 4. Виведення нового розміру та зміненого масиву
    cout << "New array size: " << n << endl;
    cout << "Modified array elements: " << endl;
    output_array(array, n);
}

// --- ГОЛОВНА ФУНКЦІЯ З БАГАТОРАЗОВИМ ВИБОРОМ ЗАВДАННЯ ---

int main() {
    int choice;

    // Цикл для багаторазового вибору одного з двох завдань
    while (true) {
        cout << "\n================ MENU ================" << endl;
        cout << "1 - Task 1 (Array29: max at odd positions)" << endl;
        cout << "2 - Task 2 (Array92: remove odd numbers)" << endl;
        cout << "0 - Exit" << endl;
        cout << "======================================" << endl;

        choice = input_int("Select task (0, 1, 2): ");

        switch (choice) {
            case 1:
                task_array_29();
                break;
            case 2:
                task_array_92();
                break;
            case 0:
                cout << "Program finished." << endl;
                return 0;
            default:
                cout << "Error! Invalid choice. Please enter 0, 1 or 2." << endl;
        }
    }
}
