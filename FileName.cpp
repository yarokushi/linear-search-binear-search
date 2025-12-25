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
















//#include <iostream>
//#include <stdexcept>
//
//using namespace std;
//
//template <typename T>
//class Queue {
//private:
//    struct Node {
//        T data;
//        Node* next;
//        Node(const T& value) : data(value), next(nullptr) {}
//    };
//
//    Node* frontPtr;   
//    Node* rearPtr;     
//    size_t count;      
//
//public:
//    Queue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}
//
//    Queue(const Queue& other) : frontPtr(nullptr), rearPtr(nullptr), count(0) {
//        Node* current = other.frontPtr;
//        while (current) {
//            enqueue(current->data);
//            current = current->next;
//        }
//    }
//
//    Queue& operator=(const Queue& other) {
//        if (this != &other) {
//            clear();
//            Node* current = other.frontPtr;
//            while (current) {
//                enqueue(current->data);
//                current = current->next;
//            }
//        }
//        return *this;
//    }
//
//    ~Queue() {
//        clear();
//    }
//
//    void enqueue(const T& value) {
//        Node* newNode = new Node(value);
//
//        if (isEmpty()) {
//            frontPtr = rearPtr = newNode;
//        }
//        else {
//            rearPtr->next = newNode;
//            rearPtr = newNode;
//        }
//        count++;
//    }
//
//    void dequeue() {
//        if (isEmpty()) {
//            throw runtime_error("Ошибка: попытка удаления из пустой очереди!");
//        }
//
//        Node* temp = frontPtr;
//        frontPtr = frontPtr->next;
//
//        if (frontPtr == nullptr) {
//            rearPtr = nullptr;
//        }
//
//        delete temp;
//        count--;
//    }
//
//    T& front() {
//        if (isEmpty()) {
//            throw runtime_error("Ошибка: очередь пуста!");
//        }
//        return frontPtr->data;
//    }
//
//    const T& front() const {
//        if (isEmpty()) {
//            throw runtime_error("Ошибка: очередь пуста!");
//        }
//        return frontPtr->data;
//    }
//
//    bool isEmpty() const {
//        return frontPtr == nullptr;
//    }
//
//    size_t size() const {
//        return count;
//    }
//
//    void clear() {
//        while (!isEmpty()) {
//            dequeue();
//        }
//    }
//
//    void display() const {
//        if (isEmpty()) {
//            cout << "Очередь пуста";
//            return;
//        }
//
//        Node* current = frontPtr;
//        cout << "Очередь: ";
//        while (current) {
//            cout << current->data;
//            if (current->next) {
//                cout << " <- ";
//            }
//            current = current->next;
//        }
//    }
//};
//
//// Пример использования
//int main() {
//    setlocale(LC_CTYPE, "rus");
//    try {
//        cout << "=== Демонстрация очереди с целыми числами ===" << endl;
//        Queue<int> intQueue;
//
//        // Добавление элементов
//        cout << "Добавляем элементы: 10, 20, 30" << endl;
//        intQueue.enqueue(10);
//        intQueue.enqueue(20);
//        intQueue.enqueue(30);
//
//        intQueue.display();
//        cout << "\nРазмер очереди: " << intQueue.size() << endl;
//
//        // Просмотр первого элемента
//        cout << "Первый элемент: " << intQueue.front() << endl;
//
//        // Удаление элементов
//        cout << "\nУдаляем первый элемент" << endl;
//        intQueue.dequeue();
//        intQueue.display();
//        cout << "\nНовый первый элемент: " << intQueue.front() << endl;
//
//        cout << "\nУдаляем еще один элемент" << endl;
//        intQueue.dequeue();
//        intQueue.display();
//        cout << "\nРазмер очереди: " << intQueue.size() << endl;
//
//        // Проверка на пустоту
//        cout << "\nОчередь пуста? " << (intQueue.isEmpty() ? "Да" : "Нет") << endl;
//
//        // Проверка исключительных ситуаций
//        cout << "\n=== Проверка исключительных ситуаций ===" << endl;
//
//        Queue<int> emptyQueue;
//
//        try {
//            emptyQueue.front(); // Должно вызвать исключение
//        }
//        catch (const runtime_error& e) {
//            cout << "Перехвачено исключение: " << e.what() << endl;
//        }
//
//        try {
//            emptyQueue.dequeue(); // Должно вызвать исключение
//        }
//        catch (const runtime_error& e) {
//            cout << "Перехвачено исключение: " << e.what() << endl;
//        }
//
//        // Пример с другим типом данных
//        cout << "\n=== Демонстрация очереди со строками ===" << endl;
//        Queue<string> stringQueue;
//
//        stringQueue.enqueue("Hello");
//        stringQueue.enqueue("World");
//        stringQueue.enqueue("!");
//
//        stringQueue.display();
//        cout << "\nРазмер очереди: " << stringQueue.size() << endl;
//
//        // Очистка очереди
//        cout << "\nОчищаем очередь" << endl;
//        stringQueue.clear();
//        stringQueue.display();
//        cout << endl;
//
//        // Тестирование копирования
//        cout << "\n=== Тестирование копирования ===" << endl;
//        Queue<int> original;
//        original.enqueue(100);
//        original.enqueue(200);
//        original.enqueue(300);
//
//        Queue<int> copy = original; // Конструктор копирования
//        cout << "Оригинал: ";
//        original.display();
//        cout << "\nКопия: ";
//        copy.display();
//
//        cout << "\nИзменяем копию..." << endl;
//        copy.dequeue();
//        copy.enqueue(400);
//
//        cout << "Оригинал после изменения копии: ";
//        original.display();
//        cout << "\nКопия после изменений: ";
//        copy.display();
//
//        cout << "\n\n=== Дополнительные тесты ===" << endl;
//
//        // Тест с числами с плавающей точкой
//        Queue<double> doubleQueue;
//        doubleQueue.enqueue(3.14);
//        doubleQueue.enqueue(2.71);
//        doubleQueue.enqueue(1.618);
//
//        cout << "Очередь double: ";
//        doubleQueue.display();
//        cout << "\nПервый элемент: " << doubleQueue.front() << endl;
//
//    }
//    catch (const exception& e) {
//        cerr << "Неперехваченное исключение: " << e.what() << endl;
//        return 1;
//    }
//
//    return 0;
//}



























//#include <iostream>
//#include <cstdlib>
//#include <ctime>
//using namespace std;
//
//class Shape {
//public:
//	virtual double area() = 0;
//	virtual void show() = 0;
//	virtual string getName() = 0;
//
//	void compareWith(Shape* other) {
//		double a1 = this->area();
//		double a2 = other->area();
//
//		this->show();
//		other->show();
//
//		if (a1 > a2) {
//			cout << this->getName() << " больше " << other->getName();
//			cout << " (" << a1 << ">" << a2 << ")" << endl;
//		}
//		else if (a2 > a1) {
//			cout << other->getName() << " больше " << this->getName();
//			cout << " (" << a2 << ">" << a1 << ")" << endl;
//		}
//		else {
//			cout << "Фигуры равны (" << a1 << "=" << a2 << ")" << endl;
//		}
//	}
//};
//
//class Ellipse : public Shape {
//	double a, b;
//public:
//	Ellipse() {
//		a = rand() % 5 + 1;
//		b = rand() % 5 + 1;
//	}
//	double area() override { return 3.14 * a * b; }
//	void show() override { cout << "Эллипс: a=" << a << " b=" << b << endl; }
//	string getName() override { return "Эллипс"; }
//};
//
//class Rectangle : public Shape {
//	double w, h;
//public:
//	Rectangle() {
//		w = rand() % 8 + 1;
//		h = rand() % 8 + 1;
//	}
//	double area() override { return w * h; }
//	void show() override { cout << "Прямоугольник: ширина=" << w << " высота=" << h << endl; }
//	string getName() override { return "Прямоугольник"; }
//};
//
//class Triangle : public Shape {
//	double b, h;
//public:
//	Triangle() {
//		b = rand() % 8 + 1;
//		h = rand() % 8 + 1;
//	}
//	double area() override { return 0.5 * b * h; }
//	void show() override { cout << "Треугольник: основание=" << b << " высота=" << h << endl; }
//	string getName() override { return "Треугольник"; }
//};
//
//int main() {
//	setlocale(LC_ALL, "Russian");
//	srand(time(0));
//	Shape* shapes[3];
//	shapes[0] = new Ellipse();
//	shapes[1] = new Rectangle();
//	shapes[2] = new Triangle();
//
//	Shape* shape1 = shapes[rand() % 3];
//	Shape* shape2 = shapes[rand() % 3];
//	shape1->compareWith(shape2);
//
//	return 0;
//}






















//#include<iostream>
//#include<string>
//
//using namespace std;
//
//class Person {
//	string name;
//	string surname;
//	string patronumic;
//	int age;
//public:
//	Person() {
//		this->name = "Ivan";
//		this->surname = "Ivanov";
//		this->patronumic = "Ivanovich";
//		this->age = 25;
//	}
//	Person(string Name, string Surname, string Patronumic, int Age) {
//		this->name = Name;
//		this->surname = Surname;
//		this->patronumic = Patronumic;
//		this->age = Age;
//	}
//	void SetAge(int a) {
//		if (a < 0) cout << "Wrong";
//		else age = a;
//	}
//	void SetName(string Name) {
//		if (Name.size() > 20) cout << "Wrong";
//		else name = Name;
//	}
//	void SetSurname(string Surname) {
//		if (Surname.size() > 20) cout << "Wrong";
//		else surname = Surname;
//	}
//	void SetPatronumic(string Patronumic) {
//		if (Patronumic.size() > 20) cout << "Wrong";
//		else patronumic = Patronumic;
//	}
//	int GetAge() const {
//		return age;
//	}
//	string GetName() const {
//		return name;
//	}
//	string GetSurname() const {
//		return surname;
//
//	}
//	string GetPatronumic() const {
//		return patronumic;
//	}
//	void Print() {
//		cout << age << " " << surname << " " << name << " " << patronumic << endl;
//	}
//};
//class Car
//{
//private:
//	Person driver;
//	string brand;
//	string number;
//
//public:
//	Car() {}
//	Car(string brand, string number)
//	{
//		this->brand = brand;
//		this->number = number;
//	}
//
//	void setDriver(const Person& driver)
//	{
//		if (driver.GetAge() < 18) {
//			cout << "Водитель несовершеннолетний" << endl;
//		}
//		this->driver = driver;
//	}
//
//	void setBrand(string brand)
//	{
//		if (brand.size() <= 20)
//		{
//			this->brand = brand;
//		}
//		else {
//			cout << "Марка автомобиля слишком длинная" << endl;
//			this->brand = "unknown";
//		}
//	}
//
//	void setNumber(string number)
//	{
//		if (number.size() <= 9)
//		{
//			this->number = number;
//		}
//		else {
//			cout << "Номер автомоблия слишком длинный" << endl;
//			this->number = "T123BG";
//		}
//	}
//
//	void driverPrint(const Person& driver)
//	{
//		cout << "Сведения об автомобиле" << endl;
//		cout << "Брэнд: " << brand << endl;
//		cout << "Номер автомобиля: " << number << endl;
//		cout << "Водитель: " << driver.GetSurname() << " " << driver.GetName() << " " << driver.GetPatronumic() << endl;
//	}
//};
//int main() {
//	setlocale(LC_CTYPE, "rus");
//	Person user1("Yaroslav", "Fedorov", "Evgenevich", 18);
//	user1.Print();
//
//	Person user2("Danila", "Ivanov", "Sergeevich", 27);
//	user2.Print();
//
//	Car car1("Toyota", "A123BC177");
//	car1.setDriver(user1);
//	car1.driverPrint(user1);
//
//	Car car2("Mercedes", "C153HG797");
//	car2.setDriver(user2);
//	car2.driverPrint(user2);
//}
