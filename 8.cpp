#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <ctime>

using namespace std;

// Структура для статистики (порівняння та перестановки)
struct SortingStats {
    long long comparisons = 0;
    long long swaps = 0;
};

// 1. Бульбашкове сортування
SortingStats bubbleSort(vector<int> arr) {
    SortingStats stats;
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            stats.comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                stats.swaps++;
            }
        }
    }
    return stats;
}

// 2. Сортування вставками 
SortingStats insertionSort(vector<int> arr) {
    SortingStats stats;
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            stats.comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                stats.swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        stats.swaps++;
    }
    return stats;
}

int main() {
    // Створюємо файл HTML
    ofstream html("sorting_results.html");

    // Записуємо "скелет" сайту та стилі
    html << "<!DOCTYPE html>\n<html lang='uk'>\n<head>\n"
         << "<meta charset='UTF-8'>\n<title>Порівняння сортувань</title>\n"
         << "<style>\n"
         << "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: #f4f7f6; color: #333; padding: 40px; }\n"
         << "h1, h2 { text-align: center; color: #2c3e50; }\n"
         << "table { width: 100%; border-collapse: collapse; background: white; box-shadow: 0 5px 15px rgba(0,0,0,0.1); margin: 30px 0; }\n"
         << "th, td {padding: 15px; text-align: center; border-bottom: 1px solid #eee; }\n"
         << "th { background: #6ab45c; color: white; }\n"
         << "tr:hover { background: #f9f9f9; }\n"
         << ".conclusions { background: white; padding: 25px; border-radius: 8px; box-shadow: 0 2px 10px rgba(0,0,0,0.05); }\n"
         << "</style>\n</head>\n<body>\n";

    html << "<h1>Порівняння алгоритмів сортування</h1>\n";
    html << "<h2>Виконала: Репчинська Лілія</h2>\n";

    html << "<table>\n<thead>\n<tr>"
         << "<th>Назва алгоритму</th><th>Довжина масиву</th><th>Стан</th>"
         << "<th>Порівняння</th><th>Перестановки</th>"
         << "</tr>\n</thead>\n<tbody>\n";

    vector<int> sizes = {100, 1000, 5000};
    // Генератор випадкових чисел
    mt19937 gen(time(0));

    for (int n : sizes) {
        vector<int> rand_v(n), sorted_v(n), rev_v(n);
        // Випадкові дані
        for (int i = 0; i < n; i++) rand_v[i] = gen() % 10000;
        // Відсортовані дані
        sorted_v = rand_v;
        sort(sorted_v.begin(), sorted_v.end());
        // Зворотний порядок
        rev_v = sorted_v;
        reverse(rev_v.begin(), rev_v.end());

        // Функція для автоматичного додавання рядка в HTML
        auto addRow = [&](string name, string state, SortingStats s) {
            html << "<tr><td>" << name << "</td><td>" << n << "</td><td>" << state 
                 << "</td><td>" << s.comparisons << "</td><td>" << s.swaps << "</td></tr>\n";
        };

        // Тестуємо обидва алгоритми 
        addRow("Bubble Sort", "Випадковий", bubbleSort(rand_v));
        addRow("Bubble Sort", "Відсортований", bubbleSort(sorted_v));
        addRow("Bubble Sort", "Зворотний", bubbleSort(rev_v));

        addRow("Insertion Sort", "Випадковий", insertionSort(rand_v));
        addRow("Insertion Sort", "Відсортований", insertionSort(sorted_v));
        addRow("Insertion Sort", "Зворотний", insertionSort(rev_v));
    }

    html << "</tbody>\n</table>\n";

    // Висновки 
    html << "<div class='conclusions'>\n<h3>Висновки:</h3>\n<ul>\n"
         << "<li>Сортування вставками працює ефективніше для вже відсортованих або частково відсортованих масивів.</li>\n"
         << "<li>Бульбашкове сортування виконує багато зайвих порівнянь навіть на ідеальних даних.</li>\n"
         << "<li> Для масиву, відсортованого у зворотному порядку, обидва алгоритми працюють повільніше, але сортування вставками потребує меньше операцій. </li>\n"
         << "</ul>\n</div>\n";

    html << "</body>\n</html>";
    html.close();

    cout << "Сайт з результатами створено: sorting_results.html" << endl;

    return 0;
}