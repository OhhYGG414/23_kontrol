#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <map>
#include <set>
#include <queue>

#include <windows.h>


struct Employee {
    std::string lastName;
    std::string position;
    std::string department;
    int salary;

    friend std::ostream& operator<<(std::ostream& os, const Employee& e) {
        os << e.lastName << " (" << e.position << ", " << e.department << ") - " << e.salary << " руб.";
        return os;
    }
};

void printEmployees(const std::vector<Employee>& employees, const std::string& title) {
    std::cout << title << ":\n";
    for (const auto& e : employees) {
        std::cout << "  " << e << "\n";
    }
    std::cout << "\n";
}

std::vector<Employee> readEmployeesFromFile(const std::string& filename) {
    std::vector<Employee> employees;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка: Файл " << filename << " не найден или отсутствует доступ.\n";
        return employees;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        Employee e;
        try {
            std::getline(ss, e.lastName, ';');
            std::getline(ss, e.position, ';');
            std::getline(ss, e.department, ';');
            std::getline(ss, token, ';'); e.salary = std::stoi(token);
            employees.push_back(e);
        }
        catch (...) {
            std::cerr << "Предупреждение: Неверный формат строки: " << line << "\n";
        }
    }

    if (employees.empty()) {
        std::cerr << "Предупреждение: Файл пуст.\n";
    }
    return employees;
}

void sortEmployees(std::vector<Employee>& employees) {
    std::sort(employees.begin(), employees.end(), [](const Employee& a, const Employee& b) {
        if (a.salary == b.salary) {
            return a.lastName < b.lastName;
        }
        return a.salary > b.salary; 
        });
}

void findFirstEmployee(const std::vector<Employee>& employees) {
    std::string searchDept;
    int minSalary;
    std::cout << "Введите отдел для поиска (например, IT): ";
    std::cin >> searchDept;
    std::cout << "Введите минимальный оклад: ";
    std::cin >> minSalary;

    auto it = std::find_if(employees.begin(), employees.end(), [&](const Employee& e) {
        return e.department == searchDept && e.salary > minSalary;
        });

    if (it != employees.end()) {
        std::cout << "Найден сотрудник: " << *it << "\n\n";
    }
    else {
        std::cout << "Сотрудник не найден.\n\n";
    }
}

void findBelowAverageSalary(const std::vector<Employee>& employees) {
    if (employees.empty()) return;

    long long totalSum = std::accumulate(employees.begin(), employees.end(), 0LL,
        [](long long sum, const Employee& e) { return sum + e.salary; });
    double average = static_cast<double>(totalSum) / employees.size();

    std::cout << "Средний оклад: " << average << "\n";

    std::vector<std::string> belowAvgNames;
    std::for_each(employees.begin(), employees.end(), [&belowAvgNames, average](const Employee& e) {
        if (e.salary < average) {
            belowAvgNames.push_back(e.lastName);
        }
        });

    std::cout << "Сотрудники с окладом ниже среднего: ";
    for (const auto& name : belowAvgNames) std::cout << name << " ";
    std::cout << "\n\n";
}

void raiseProgrammerSalary(std::vector<Employee>& employees) {
    std::for_each(employees.begin(), employees.end(), [](Employee& e) {
        if (e.position == "Программист") {
            e.salary = static_cast<int>(e.salary * 1.15); 
        }
        });
}

void removeLowSalaryEmployees(std::vector<Employee>& employees) {
    int threshold;
    std::cout << "Введите порог оклада для удаления (строго ниже): ";
    std::cin >> threshold;

    employees.erase(
        std::remove_if(employees.begin(), employees.end(), [threshold](const Employee& e) {
            return e.salary < threshold;
            }),
        employees.end()
    );
    std::cout << "Сотрудники с окладом < " << threshold << " удалены.\n\n";
}

class SalaryRange {
    int low, high;
public:
    SalaryRange(int l, int h) : low(l), high(h) {}
    bool operator()(const Employee& e) const {
        return e.salary >= low && e.salary <= high;
    }
};

void countEmployeesInRange(const std::vector<Employee>& employees) {
    int minS, maxS;
    std::cout << "Введите минимальный оклад для диапазона: ";
    std::cin >> minS;
    std::cout << "Введите максимальный оклад для диапазона: ";
    std::cin >> maxS;

    SalaryRange functor(minS, maxS);
    int count = std::count_if(employees.begin(), employees.end(), functor);

    std::cout << "Количество сотрудников с окладом от " << minS << " до " << maxS << ": " << count << "\n\n";
}

void groupAndSortByDepartment(const std::vector<Employee>& employees) {
    std::cout << "--- Группировка по отделам ---\n";
    std::map<std::string, std::vector<Employee>> grouped;

    std::for_each(employees.begin(), employees.end(), [&grouped](const Employee& e) {
        grouped[e.department].push_back(e);
        });

    std::for_each(grouped.begin(), grouped.end(), [](auto& pair) {
        std::sort(pair.second.begin(), pair.second.end(), [](const Employee& a, const Employee& b) {
            return a.salary > b.salary;
            });
        });

    for (const auto& pair : grouped) {
        std::cout << "Отдел " << pair.first << ":\n";
        for (const auto& e : pair.second) {
            std::cout << "  " << e.lastName << ", " << e.position << " - " << e.salary << "\n";
        }
    }
    std::cout << "\n";
}

void printUniquePositions(const std::vector<Employee>& employees) {
    std::cout << "--- Уникальные должности ---\n";
    std::set<std::string> positions;

    std::for_each(employees.begin(), employees.end(), [&positions](const Employee& e) {
        positions.insert(e.position);
        });

    for (const auto& pos : positions) {
        std::cout << pos << "\n";
    }
    std::cout << "\n";
}

void fastSearchByLastName(const std::vector<Employee>& employees) {
    std::cout << "--- Быстрый поиск по фамилии ---\n";

    std::map<std::string, Employee> fastLookup;
    std::for_each(employees.begin(), employees.end(), [&fastLookup](const Employee& e) {
        fastLookup[e.lastName] = e;
        });

    std::string searchName;
    std::cout << "Введите фамилию: ";
    std::cin >> searchName;

    auto it = fastLookup.find(searchName);
    if (it != fastLookup.end()) {
        std::cout << "Оклад сотрудника: " << it->second.salary << "\n\n";
    }
    else {
        std::cout << "Не найден\n\n";
    }
}

void top3SalariesQueue(const std::vector<Employee>& employees) {
    std::cout << "--- Топ-3 высоких оклада ---\n";

    auto cmp = [](const Employee& a, const Employee& b) {
        if (a.salary == b.salary) return a.lastName > b.lastName;
        return a.salary < b.salary;
        };

    std::priority_queue<Employee, std::vector<Employee>, decltype(cmp)> pq(cmp);

    std::for_each(employees.begin(), employees.end(), [&pq](const Employee& e) {
        pq.push(e);
        });

    for (int i = 1; i <= 3 && !pq.empty(); ++i) {
        Employee top = pq.top();
        pq.pop();
        std::cout << i << ". " << top.lastName << " - " << top.salary << " руб.\n";
    }
    std::cout << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::vector<Employee> employees = readEmployeesFromFile("employees.txt");
    if (employees.empty()) return 1;

    printEmployees(employees, "Исходные данные");

    sortEmployees(employees);
    printEmployees(employees, "Сортировка (по убыванию оклада)");

    findFirstEmployee(employees);
    findBelowAverageSalary(employees);

    raiseProgrammerSalary(employees);
    printEmployees(employees, "После повышения оклада программистам (+15%)");

    removeLowSalaryEmployees(employees);
    printEmployees(employees, "После удаления сотрудников с низким окладом");

    countEmployeesInRange(employees);

    groupAndSortByDepartment(employees);
    printUniquePositions(employees);
    fastSearchByLastName(employees);
    top3SalariesQueue(employees);

    return 0;
}