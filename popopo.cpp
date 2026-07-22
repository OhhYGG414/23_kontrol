#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <fstream>
#include <limits>

// ---------------------------------------------------------
// 1. Классы
// ---------------------------------------------------------

class Vehicle
{
protected:
    std::string brand;
    std::string model;
    int32_t year;
    double mileage;
    double price;

public:
    Vehicle(std::string b, std::string m, int32_t y, double mil, double p)
        : brand(std::move(b)), model(std::move(m)), year(y), mileage(mil), price(p) {
    }

    virtual ~Vehicle() = default;

    virtual void Info() const
    {
        std::cout << "Марка: " << brand << ", Модель: " << model << ", Год: " << year << ", Пробег: " << mileage
            << " Км, Цена: " << price << " руб.\n";
    }

    virtual double calculateTax() const = 0;

    virtual double calculateDepreciation(int32_t currentYear) const
    {
        int32_t yearsOld = std::max(0, currentYear - year);
        double depreciation = price * yearsOld / 20.0;
        return std::min(price, depreciation);
    }

    virtual std::string getType() const = 0;

    int getYear() const { return year; }
    double getPrice() const { return price; }
    double getMileage() const { return mileage; }
    std::string getBrand() const { return brand; }

    virtual void saveToFile(std::ofstream& out) const
    {
        out << brand << " " << model << " " << year << " " << mileage << " " << price << " ";
    }
};

class Car : public Vehicle {
private:
    std::string bodyType;
    int32_t engineCC;

public: // ИСПРАВЛЕНИЕ: Добавлен public
    Car(std::string b, std::string m, int32_t y, double mil, double p, std::string bt, int32_t ecc)
        : Vehicle(std::move(b), std::move(m), y, mil, p), bodyType(std::move(bt)), engineCC(ecc) {
    }

    void Info() const override
    {
        std::cout << "Легковой ";
        Vehicle::Info();
        std::cout << " Кузов: " << bodyType << ", Объем двигателя: " << engineCC << " см^3\n";
    }

    double calculateTax() const override
    {
        return (engineCC / 30.0) * 2.5;
    }

    std::string getType() const override
    {
        return "Car";
    }

    // ИСПРАВЛЕНИЕ: Добавлено переопределение сохранения
    void saveToFile(std::ofstream& out) const override {
        out << "1 ";
        Vehicle::saveToFile(out);
        out << bodyType << " " << engineCC << "\n";
    }
};

class Truck : public Vehicle
{
private:
    double capacity;
    bool hasTrailer;

public:
    Truck(std::string b, std::string m, int32_t y, double mil, double p, double cap, bool tr)
        : Vehicle(std::move(b), std::move(m), y, mil, p), capacity(cap), hasTrailer(tr) {
    }

    void Info() const override
    {
        std::cout << "Грузовик ";
        Vehicle::Info();
        // ИСПРАВЛЕНИЕ: Добавлен вывод наличия прицепа
        std::cout << " Грузоподъемность: " << capacity << " т, Прицеп: " << (hasTrailer ? "Да" : "Нет") << '\n';
    }

    double calculateTax() const override
    {
        return capacity * 5.0;
    }

    std::string getType() const override
    {
        return "Truck";
    }

    // ИСПРАВЛЕНИЕ: Добавлено переопределение сохранения
    void saveToFile(std::ofstream& out) const override {
        out << "2 ";
        Vehicle::saveToFile(out);
        out << capacity << " " << hasTrailer << "\n";
    }
};

class Motorcycle : public Vehicle
{
private:
    int32_t engineCC;
    bool hasSidecar;

public:
    Motorcycle(std::string b, std::string m, int32_t y, double mil, double p, int32_t ecc, bool sc)
        : Vehicle(std::move(b), std::move(m), y, mil, p), engineCC(ecc), hasSidecar(sc) {
    }

    void Info() const override
    {
        std::cout << "Мотоцикл ";
        Vehicle::Info();
        // ИСПРАВЛЕНИЕ: Добавлен вывод наличия коляски
        std::cout << " Объем двигателя: " << engineCC << " см3, Коляска: " << (hasSidecar ? "Да" : "Нет") << '\n';
    }

    double calculateTax() const override
    {
        return engineCC * 1.0;
    }

    std::string getType() const override
    {
        return "Motorcycle";
    }

    // ИСПРАВЛЕНИЕ: Добавлено переопределение сохранения
    void saveToFile(std::ofstream& out) const override {
        out << "3 ";
        Vehicle::saveToFile(out);
        out << engineCC << " " << hasSidecar << "\n";
    }
};

// ---------------------------------------------------------
// 2. Вспомогательные функции ввода
// ---------------------------------------------------------

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

template <typename T>
T readValue(const std::string& prompt) {
    std::cout << prompt;
    T val;
    if (!(std::cin >> val)) {
        clearInput();
        throw std::invalid_argument("Ошибка: ожидался числовой ввод!");
    }
    if constexpr (std::is_arithmetic_v<T>) {
        if (val < 0) {
            throw std::invalid_argument("Ошибка: значение не может быть отрицательным!");
        }
    }
    return val;
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string val;
    std::cin >> val;
    return val;
}

// ---------------------------------------------------------
// 3. Свободные функции управления парком
// ---------------------------------------------------------

using FleetVector = std::vector<std::unique_ptr<Vehicle>>;

void addVehicle(FleetVector& vehicles) {
    std::cout << "\nВыберите тип ТС:\n1. Легковой\n2. Грузовик\n3. Мотоцикл\nВаш выбор: ";
    int type;
    if (!(std::cin >> type)) {
        clearInput();
        throw std::invalid_argument("Неверный ввод типа!");
    }

    std::string brand = readString("Введите марку (без пробелов): ");
    std::string model = readString("Введите модель (без пробелов): ");
    int32_t year = readValue<int32_t>("Введите год выпуска: ");
    double mileage = readValue<double>("Введите пробег (км): ");
    double price = readValue<double>("Введите стоимость (руб): ");

    if (type == 1) {
        std::string bodyType = readString("Введите тип кузова (без пробелов): ");
        int32_t engine = readValue<int32_t>("Введите объем двигателя (см3): ");
        vehicles.push_back(std::make_unique<Car>(brand, model, year, mileage, price, bodyType, engine));
    }
    else if (type == 2) {
        double capacity = readValue<double>("Введите грузоподъемность (т): ");
        bool hasTrailer = readValue<int>("Есть прицеп? (1-Да, 0-Нет): ") != 0;
        vehicles.push_back(std::make_unique<Truck>(brand, model, year, mileage, price, capacity, hasTrailer));
    }
    else if (type == 3) {
        int32_t engine = readValue<int32_t>("Введите объем двигателя (см3): ");
        bool hasSidecar = readValue<int>("Есть коляска? (1-Да, 0-Нет): ") != 0;
        vehicles.push_back(std::make_unique<Motorcycle>(brand, model, year, mileage, price, engine, hasSidecar));
    }
    else {
        std::cout << "Неизвестный тип ТС.\n";
        return;
    }
    std::cout << "Транспортное средство успешно добавлено.\n";
}

void displayAll(const FleetVector& vehicles) {
    if (vehicles.empty()) {
        std::cout << "Парк транспортных средств пуст.\n";
        return;
    }
    for (size_t i = 0; i < vehicles.size(); ++i) {
        std::cout << "[" << i << "] ";
        vehicles[i]->Info(); // У тебя метод называется Info, используем его
    }
}

void removeVehicle(FleetVector& vehicles) {
    if (vehicles.empty()) throw std::out_of_range("Парк пуст, удалять нечего!");

    displayAll(vehicles);
    int index = readValue<int>("Введите индекс ТС для удаления (от 0): ");

    if (index < 0 || index >= vehicles.size()) {
        throw std::out_of_range("Ошибка: попытка удалить несуществующий элемент!");
    }
    vehicles.erase(vehicles.begin() + index);
    std::cout << "ТС удалено.\n";
}

void searchVehicles(const FleetVector& vehicles) {
    std::string searchBrand = readString("Введите марку для поиска (или 'all' для пропуска): ");
    int32_t minYear = readValue<int32_t>("Введите минимальный год выпуска: ");

    std::cout << "--- Результаты поиска ---\n";
    bool found = false;

    std::for_each(vehicles.begin(), vehicles.end(), [&](const std::unique_ptr<Vehicle>& v) {
        bool brandMatch = (searchBrand == "all" || v->getBrand() == searchBrand);
        bool yearMatch = (v->getYear() >= minYear);

        if (brandMatch && yearMatch) {
            v->Info();
            found = true;
        }
        });

    if (!found) std::cout << "Ничего не найдено.\n";
}

void sortVehicles(FleetVector& vehicles) {
    if (vehicles.empty()) return;

    std::cout << "Сортировать по:\n1. Году выпуска\n2. Стоимости\n3. Пробегу\nВыбор: ";
    int criteria = readValue<int>("");

    std::cout << "Направление:\n1. По возрастанию\n2. По убыванию\nВыбор: ";
    int dir = readValue<int>("");
    bool asc = (dir == 1);

    std::sort(vehicles.begin(), vehicles.end(), [criteria, asc](const auto& a, const auto& b) {
        if (criteria == 1) return asc ? (a->getYear() < b->getYear()) : (a->getYear() > b->getYear());
        if (criteria == 2) return asc ? (a->getPrice() < b->getPrice()) : (a->getPrice() > b->getPrice());
        if (criteria == 3) return asc ? (a->getMileage() < b->getMileage()) : (a->getMileage() > b->getMileage());
        return false;
        });

    std::cout << "Сортировка выполнена.\n";
}

void showStatistics(const FleetVector& vehicles) {
    if (vehicles.empty()) {
        std::cout << "Парк пуст.\n";
        return;
    }

    double totalValue = std::accumulate(vehicles.begin(), vehicles.end(), 0.0,
        [](double sum, const auto& v) { return sum + v->getPrice(); });

    double totalMileage = std::accumulate(vehicles.begin(), vehicles.end(), 0.0,
        [](double sum, const auto& v) { return sum + v->getMileage(); });

    std::cout << "\n--- Статистика парка ---\n";
    std::cout << "Суммарная стоимость: " << totalValue << " руб.\n";
    std::cout << "Суммарный пробег: " << totalMileage << " км.\n";
    std::cout << "Налоги на каждое ТС:\n";

    for (const auto& v : vehicles) {
        std::cout << " - " << v->getBrand() << " " << v->getType()
            << ": " << v->calculateTax() << " руб.\n";
    }
}

void saveToFile(const FleetVector& vehicles) {
    std::string filename = readString("Введите имя файла для сохранения (например, data.txt): ");
    std::ofstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл для записи!");

    for (const auto& v : vehicles) {
        v->saveToFile(file);
    }
    std::cout << "Данные успешно сохранены.\n";
}

void loadFromFile(FleetVector& vehicles) {
    std::string filename = readString("Введите имя файла для загрузки: ");
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл для чтения!");

    vehicles.clear();

    int type;
    std::string brand, model;
    int32_t year;
    double mileage, price;

    while (file >> type >> brand >> model >> year >> mileage >> price) {
        if (type == 1) {
            std::string bodyType;
            int32_t engine;
            file >> bodyType >> engine;
            vehicles.push_back(std::make_unique<Car>(brand, model, year, mileage, price, bodyType, engine));
        }
        else if (type == 2) {
            double capacity;
            bool hasTrailer;
            file >> capacity >> hasTrailer;
            vehicles.push_back(std::make_unique<Truck>(brand, model, year, mileage, price, capacity, hasTrailer));
        }
        else if (type == 3) {
            int32_t engine;
            bool hasSidecar;
            file >> engine >> hasSidecar;
            vehicles.push_back(std::make_unique<Motorcycle>(brand, model, year, mileage, price, engine, hasSidecar));
        }
    }
    std::cout << "Данные успешно загружены из файла.\n";
}

// ---------------------------------------------------------
// 4. Главная функция
// ---------------------------------------------------------

int main()
{
    setlocale(LC_ALL, "Russian");

    FleetVector vehicles;
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n=========== МЕНЮ ПАРКА ТС ===========\n"
            << "1. Добавить ТС\n"
            << "2. Удалить ТС\n"
            << "3. Вывод всех ТС\n"
            << "4. Поиск ТС\n"
            << "5. Сортировка парка\n"
            << "6. Статистика (Налоги, пробег, цена)\n"
            << "7. Сохранить в файл\n"
            << "8. Загрузить из файла\n"
            << "0. Выход\n"
            << "=====================================\n"
            << "Выберите действие: ";

        try {
            if (!(std::cin >> choice)) {
                clearInput();
                throw std::invalid_argument("Введите число от 0 до 8!");
            }

            switch (choice) {
            case 1: addVehicle(vehicles); break;
            case 2: removeVehicle(vehicles); break;
            case 3: displayAll(vehicles); break;
            case 4: searchVehicles(vehicles); break;
            case 5: sortVehicles(vehicles); break;
            case 6: showStatistics(vehicles); break;
            case 7: saveToFile(vehicles); break;
            case 8: loadFromFile(vehicles); break;
            case 0: std::cout << "Завершение программы.\n"; break;
            default: std::cout << "Неверный выбор. Попробуйте еще раз.\n";
            }
        }
        catch (const std::invalid_argument& e) {
            std::cerr << "\n[ОШИБКА ВВОДА]: " << e.what() << "\n";
        }
        catch (const std::out_of_range& e) {
            std::cerr << "\n[ОШИБКА ДОСТУПА]: " << e.what() << "\n";
        }
        catch (const std::runtime_error& e) {
            std::cerr << "\n[ОШИБКА ФАЙЛА]: " << e.what() << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "\n[НЕИЗВЕСТНАЯ ОШИБКА]: " << e.what() << "\n";
        }
    }

    return 0;
}