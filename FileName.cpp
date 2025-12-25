#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

// Линейный поиск
int linearSearch(const vector<int>& arr, int target) {
    for (size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Бинарный поиск (предполагает отсортированный массив)
int binarySearch(const vector<int>& arr, int target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -1;
}

// Генерация уникального набора данных
vector<int> generateDataSet(int size, mt19937& gen) {
    vector<int> data(size);
    uniform_int_distribution<int> dist(1, size * 10);

    // Генерируем уникальные значения
    for (int i = 0; i < size; ++i) {
        data[i] = dist(gen);
    }

    // Сортируем для бинарного поиска
    sort(data.begin(), data.end());

    // Удаляем дубликаты (необязательно, но улучшает качество тестирования)
    auto last = unique(data.begin(), data.end());
    data.erase(last, data.end());

    // Если после удаления дубликатов размер уменьшился, добавляем новые элементы
    while (data.size() < static_cast<size_t>(size)) {
        data.push_back(dist(gen));
        sort(data.begin(), data.end());
        auto last = unique(data.begin(), data.end());
        data.erase(last, data.end());
    }

    return data;
}

// Тестирование на одном наборе данных
void testSearchAlgorithms(const vector<int>& data, long long& linearTime, long long& binaryTime, mt19937& gen) {
    uniform_int_distribution<int> indexDist(0, static_cast<int>(data.size()) - 1);

    // Выбираем 100 случайных элементов для поиска в каждом наборе данных
    const int searchesPerDataset = 100;

    // Время для линейного поиска
    auto startLinear = chrono::high_resolution_clock::now();
    for (int i = 0; i < searchesPerDataset; ++i) {
        int randomIndex = indexDist(gen);
        int target = data[randomIndex];
        int result = linearSearch(data, target);

        // Проверка результата
        if (result != randomIndex && result != -1) {
            cerr << "Ошибка в линейном поиске!" << endl;
        }
    }
    auto endLinear = chrono::high_resolution_clock::now();
    linearTime = chrono::duration_cast<chrono::nanoseconds>(endLinear - startLinear).count() / searchesPerDataset;

    // Время для бинарного поиска
    auto startBinary = chrono::high_resolution_clock::now();
    for (int i = 0; i < searchesPerDataset; ++i) {
        int randomIndex = indexDist(gen);
        int target = data[randomIndex];
        int result = binarySearch(data, target);

        // Проверка результата
        if (result != randomIndex && result != -1) {
            cerr << "Ошибка в бинарном поиске!" << endl;
        }
    }
    auto endBinary = chrono::high_resolution_clock::now();
    binaryTime = chrono::duration_cast<chrono::nanoseconds>(endBinary - startBinary).count() / searchesPerDataset;
}

int main() {
    setlocale(LC_CTYPE, "rus");
    // Размеры массивов для тестирования
    vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000 };

    // Количество наборов данных для каждого размера
    int numDatasets = 100;

    // Генератор случайных чисел
    mt19937 gen(random_device{}());

    cout << "Сравнение линейного и бинарного поиска" << endl;
    cout << "=======================================" << endl << endl;

    for (int size : sizes) {
        cout << "Тестирование для размера массива: " << size << " элементов" << endl;
        cout << "Генерация " << numDatasets << " наборов данных..." << endl;

        long long totalLinearTime = 0;
        long long totalBinaryTime = 0;

        for (int datasetNum = 0; datasetNum < numDatasets; ++datasetNum) {
            // Генерация набора данных
            vector<int> data = generateDataSet(size, gen);

            // Тестирование алгоритмов на этом наборе
            long long linearTime = 0;
            long long binaryTime = 0;
            testSearchAlgorithms(data, linearTime, binaryTime, gen);

            totalLinearTime += linearTime;
            totalBinaryTime += binaryTime;

            // Прогресс
            if ((datasetNum + 1) % 10 == 0) {
                cout << "  Обработано: " << datasetNum + 1 << "/" << numDatasets << " наборов" << endl;
            }
        }

        // Вычисляем среднее время в наносекундах
        double avgLinearTime = static_cast<double>(totalLinearTime) / numDatasets;
        double avgBinaryTime = static_cast<double>(totalBinaryTime) / numDatasets;

        // Вывод результатов
        cout << "\nРезультаты для размера " << size << ":" << endl;
        cout << "  Среднее время линейного поиска: " << fixed << setprecision(2)
            << avgLinearTime << " нс" << endl;
        cout << "  Среднее время бинарного поиска: " << fixed << setprecision(2)
            << avgBinaryTime << " нс" << endl;

        // Вычисляем и выводим отношение времен
        if (avgBinaryTime > 0) {
            double ratio = avgLinearTime / avgBinaryTime;
            cout << "  Линейный поиск медленнее в " << fixed << setprecision(2)
                << ratio << " раз" << endl;
        }

        cout << "\n" << string(50, '-') << "\n" << endl;
    }

    cout << "Тестирование завершено!" << endl;

    return 0;
}
