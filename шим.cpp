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
#include <iomanip>
#include <stdexcept>
#include <windows.h>


struct Order
{
    int id;
    std::string product;
    int quantity;
    int pricePerUnit;

    int total() const 
    {
        return quantity * pricePerUnit;
    }

  
    friend std::ostream& operator<<(std::ostream& os, const Order& o) {
        os << o.id << " " << o.product << " " << o.quantity << " "
            << o.pricePerUnit << " (" << o.total() << ")";
        return os;
    }
};

void printOrders(const std::vector<Order>& orders, const std::string& title) 
{
    std::cout << title << ":\n";
    for (const auto& o : orders) 
    {
        std::cout << o << "\n";
    }
    std::cout << "\n";
}

std::vector<Order> readOrdersFromFile(const std::string& filename)
{
    std::vector<Order> orders;
    std::ifstream file(filename);

    if (!file.is_open()) 
    {
        std::cerr << "Ошибка: Файл " << filename << " не найден или отсутствует доступ.\n";
        return orders;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }
        std::stringstream ss(line);
        std::string token;
        Order o{};
        
            std::getline(ss, token, ';'); o.id = std::stoi(token);
            std::getline(ss, token, ';'); o.product = token;
            std::getline(ss, token, ';'); o.quantity = std::stoi(token);
            std::getline(ss, token, ';'); o.pricePerUnit = std::stoi(token);
            orders.push_back(o);
    }

    if (orders.empty()) {
        std::cerr << "Предупреждение: Файл пуст или не содержит данных.\n";
    }

    return orders;
}

void sortOrders(std::vector<Order>& orders) 
{
    std::sort(orders.begin(), orders.end(), [](const Order& a, const Order& b)
        {
        if (a.total() == b.total())
        {
            return a.id < b.id; 
        }
        return a.total() > b.total(); 
        });
}

void findFirstOrder(const std::vector<Order>& orders) 
{
    std::string searchProduct;
    int minQuantity;
    std::cout << "Введите название товара для поиска: ";
    std::cin >> searchProduct;
    std::cout << "Введите минимальное количество единиц: ";
    std::cin >> minQuantity;

    auto it = std::find_if(orders.begin(), orders.end(), [&](const Order& o)
        {
        return o.product == searchProduct && o.quantity > minQuantity;
        });

    if (it != orders.end())
    {
        std::cout << "Найден заказ: " << *it << "\n\n";
    }
    else
    {
        std::cout << "Заказ не найден.\n\n";
    }
}

void findAboveAverageOrders(const std::vector<Order>& orders) 
{
    if (orders.empty()) return;

   
    long long totalSum = std::accumulate(orders.begin(), orders.end(), 0LL,
        [](long long sum, const Order& o) {
            return sum + o.total();
        });
    double average = static_cast<double>(totalSum) / orders.size();

    std::cout << "Средняя стоимость заказа: " << average << "\n";

    std::vector<int> highValueIds;
    std::for_each(orders.begin(), orders.end(), [&highValueIds, average](const Order& o) {
        if (o.total() > average) {
            highValueIds.push_back(o.id);
        }
        });

    std::cout << "Заказы выше средней: ";
    for (int id : highValueIds) std::cout << id << " ";
    std::cout << "\n\n";
}

void applyMouseDiscount(std::vector<Order>& orders) {
    std::for_each(orders.begin(), orders.end(), [](Order& o) {
        if (o.product == "Мышь") 
        {
            o.pricePerUnit = static_cast<int>(o.pricePerUnit * 0.9);
        }
        });
}

void removeLowQuantityOrders(std::vector<Order>& orders) {
    int threshold;
    std::cout << "Введите порог для удаления (удалить, если количество меньше): ";
    std::cin >> threshold;

    orders.erase(
        std::remove_if(orders.begin(), orders.end(), [threshold](const Order& o) {
            return o.quantity < threshold;
            }),
        orders.end()
    );
    std::cout << "Выполнено удаление (порог < " << threshold << ").\n\n";
}

class TotalInRange
{
    int minTotal;
    int maxTotal;
public:
    TotalInRange(int min, int max) : minTotal(min), maxTotal(max) {}
    bool operator()(const Order& o) const {
        return o.total() >= minTotal && o.total() <= maxTotal;
    }
};

void countOrdersInRange(const std::vector<Order>& orders) {
    int minT, maxT;
    std::cout << "Введите минимальную стоимость для диапазона: ";
    std::cin >> minT;
    std::cout << "Введите максимальную стоимость для диапазона: ";
    std::cin >> maxT;

    TotalInRange functor(minT, maxT);
    int count = std::count_if(orders.begin(), orders.end(), functor);

    std::cout << "Количество заказов с итогом от " << minT << " до " << maxT << ": " << count << "\n\n";
}

void groupAndSortProducts(const std::vector<Order>& orders) {
    std::cout << "=== Часть 2. Контейнеры ===\n";
    std::cout << "--- Группировка по товарам ---\n";

    std::map<std::string, std::vector<Order>> grouped;

    std::for_each(orders.begin(), orders.end(), [&grouped](const Order& o) {
        grouped[o.product].push_back(o);
        });

    std::for_each(grouped.begin(), grouped.end(), [](auto& pair) {
        std::sort(pair.second.begin(), pair.second.end(), [](const Order& a, const Order& b) {
            return a.quantity > b.quantity; 
            });
        });

    for (const auto& pair : grouped) {
        std::cout << pair.first << ":\n";
        for (const auto& o : pair.second) {
            std::cout << "  " << o.id << " " << o.quantity << "шт x " << o.pricePerUnit << " = " << o.total() << "\n";
        }
    }
    std::cout << "\n";
}

void printUniqueProducts(const std::vector<Order>& orders) {
    std::cout << "--- Уникальные товары ---\n";
    std::set<std::string> uniqueProducts;

    std::for_each(orders.begin(), orders.end(), [&uniqueProducts](const Order& o) {
        uniqueProducts.insert(o.product);
        });

    for (const auto& prod : uniqueProducts) {
        std::cout << prod << "\n";
    }
    std::cout << "\n";
}

void fastSearchById(const std::vector<Order>& orders) {
    std::cout << " Поиск по номеру заказа\n";

    std::map<int, Order> fastLookup;
    std::for_each(orders.begin(), orders.end(), [&fastLookup](const Order& o) {
        fastLookup[o.id] = o;
        });

    int searchId;
    std::cout << "Введите номер заказа: ";
    std::cin >> searchId;

    auto it = fastLookup.find(searchId);
    if (it != fastLookup.end()) {
        std::cout << "Итоговая стоимость: " << it->second.total() << "\n\n";
    }
    else {
        std::cout << "Заказ не найден\n\n";
    }
}

void top3OrdersQueue(const std::vector<Order>& orders) {
    std::cout << "--- Топ-3 заказа по стоимости ---\n";

    auto cmp = [](const Order& a, const Order& b) {
        if (a.total() == b.total()) {
            return a.quantity < b.quantity; 
        }
        return a.total() < b.total();
        };

    std::priority_queue<Order, std::vector<Order>, decltype(cmp)> pq(cmp);

    std::for_each(orders.begin(), orders.end(), [&pq](const Order& o) {
        pq.push(o);
        });

    for (int i = 1; i <= 3 && !pq.empty(); ++i) {
        Order top = pq.top();
        pq.pop();
        std::cout << i << ". " << top.id << " " << top.product << " " << top.total() << "\n";
    }
    std::cout << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "Чтение данных...\n";
    std::vector<Order> orders = readOrdersFromFile("orders.txt");
    if (orders.empty()) return 1;

    printOrders(orders, "Исходные данные");
    sortOrders(orders);
    printOrders(orders, "Сортировка по убыванию итоговой стоимости");

    findAboveAverageOrders(orders);

  
    findFirstOrder(orders); 

    applyMouseDiscount(orders);
    printOrders(orders, "После снижения цены на мыши (10%)");

   
    removeLowQuantityOrders(orders); 
    printOrders(orders, "Остались заказы после удаления");

    
    countOrdersInRange(orders); 

    groupAndSortProducts(orders);
    printUniqueProducts(orders);
    fastSearchById(orders);
    top3OrdersQueue(orders);

    return 0;
}