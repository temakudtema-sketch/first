#include <iostream>
#include <string>

using namespace std;

// Базовый класс 1 - Двигатель
class Engine {
protected:
    string engineType;
    int horsepower;

public:
    Engine(string type, int hp) : engineType(type), horsepower(hp) {
        cout << "Конструктор Engine: " << engineType << endl;
    }

    virtual ~Engine() {
        cout << "Деструктор Engine: " << engineType << endl;
    }

    void startEngine() {
        cout << "Двигатель " << engineType << " запущен! Мощность: "
            << horsepower << " л.с." << endl;
    }

    void stopEngine() {
        cout << "Двигатель " << engineType << " остановлен!" << endl;
    }
};

// Базовый класс 2 - Транспортное средство
class Vehicle {
protected:
    string brand;
    int maxSpeed;

public:
    Vehicle(string brandName, int speed) : brand(brandName), maxSpeed(speed) {
        cout << "Конструктор Vehicle: " << brand << endl;
    }

    virtual ~Vehicle() {
        cout << "Деструктор Vehicle: " << brand << endl;
    }

    void displayInfo() {
        cout << "Марка: " << brand << ", Макс. скорость: " << maxSpeed << " км/ч" << endl;
    }

    virtual void move() {
        cout << "Транспортное средство движется" << endl;
    }
};

// Производный класс - Автомобиль (наследуется от Engine и Vehicle)
class Car : public Engine, public Vehicle {
private:
    int numberOfDoors;

public:
    // Конструктор Car должен инициализировать оба базовых класса
    Car(string brand, int speed, string engineType, int hp, int doors)
        : Engine(engineType, hp), Vehicle(brand, speed), numberOfDoors(doors) {
        cout << "Конструктор Car: " << brand << " с " << doors << " дверями" << endl;
    }

    ~Car() {
        cout << "Деструктор Car: " << brand << endl;
    }

    // Переопределение виртуальной функции
    void move() override {
        cout << "Автомобиль " << brand << " едет по дороге" << endl;
    }

    void displayCarInfo() {
        // Используем методы из обоих базовых классов
        displayInfo();  // Из Vehicle
        startEngine();  // Из Engine
        cout << "Количество дверей: " << numberOfDoors << endl;
    }

    // Собственный метод класса Car
    void honk() {
        cout << "Автомобиль " << brand << " сигналит: Би-бип!" << endl;
    }
};

// Другой пример с виртуальным наследованием (для решения проблемы ромбовидного наследования)
class PoweredDevice {
protected:
    int power;

public:
    PoweredDevice(int p) : power(p) {
        cout << "Конструктор PoweredDevice: мощность " << power << "W" << endl;
    }

    void showPower() {
        cout << "Мощность устройства: " << power << "W" << endl;
    }
};

// Виртуальное наследование предотвращает дублирование PoweredDevice
class Scanner : virtual public PoweredDevice {
public:
    Scanner(int p) : PoweredDevice(p) {
        cout << "Конструктор Scanner" << endl;
    }

    void scan() {
        cout << "Сканирование документа..." << endl;
    }
};

class Printer : virtual public PoweredDevice {
public:
    Printer(int p) : PoweredDevice(p) {
        cout << "Конструктор Printer" << endl;
    }

    void print() {
        cout << "Печать документа..." << endl;
    }
};

// Множественное наследование с виртуальными базовыми классами
class Copier : public Scanner, public Printer {
public:
    // При виртуальном наследовании PoweredDevice инициализируется только здесь
    Copier(int p) : PoweredDevice(p), Scanner(p), Printer(p) {
        cout << "Конструктор Copier" << endl;
    }

    void copy() {
        cout << "Копирование документа..." << endl;
        scan();
        print();
    }
};

int main() {
    setlocale(LC_ALL, "rus");
    cout << "=== Демонстрация множественного наследования ===" << endl;

    // Создаем объект Car, который наследует от Engine и Vehicle
    Car myCar("Toyota", 180, "V6", 200, 4);
    cout << endl;

    // Используем методы из разных базовых классов
    myCar.displayCarInfo();
    cout << endl;

    myCar.move();  // Переопределенный метод
    myCar.honk();  // Собственный метод Car
    cout << endl;

    // Можно вызывать методы напрямую из базовых классов
    myCar.Vehicle::displayInfo();
    myCar.Engine::startEngine();
    cout << endl;

    cout << "=== Демонстрация виртуального наследования ===" << endl;
    Copier officeCopier(1500);
    cout << endl;

    officeCopier.copy();
    cout << endl;

    // Благодаря виртуальному наследованию, нет неоднозначности
    officeCopier.showPower();  // Вызывается один экземпляр PoweredDevice

    cout << endl << "=== Завершение программы ===" << endl;
    cout << "HELLOOOOOOOOOOOOOOOOOOOOOOOOOOOOOW";
    return 0;
}