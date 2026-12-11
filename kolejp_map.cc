#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

// Struktura reprezentująca zgłoszenie w kolejce priorytetowej
struct Ticket
{
    int priority; // Im wyższa liczba, tym ważniejsze zgłoszenie
    std::string title;

    // Operator < jest wymagany przez domyślne std::priority_queue (max-heap)
    bool operator<(const Ticket &other) const
    {
        return priority < other.priority;
    }
};

int main()
{
    std::cout << "=== 1. DEMONSTRACJA std::map ===\n";
    std::map<int, std::string> employees;

    // Metody wstawiania specyficzne dla mapy i asocjacyjnych
    employees.insert({102, "Anna Nowak"});
    employees[101] = "Jan Kowalski";                   // operator[] tworzy wpis, jeśli nie istnieje
    employees.insert_or_assign(102, "Anna Zielinska"); // C++17: nadpisuje istniejący klucz
    employees.try_emplace(103, "Piotr Wisniewski");    // C++17: wstawia tylko jeśli klucza brak

    // Dostęp i wyszukiwanie
    std::cout << "Pracownik 101 (at): " << employees.at(101) << "\n";

    // UWAGA: operator[] dla nieistniejącego klucza tworzy pusty wpis!
    std::cout << "Nieistniejacy 999 przez []: '" << employees[999] << "'\n";
    std::cout << "Rozmiar po uzyciu [] na 999: " << employees.size() << "\n";

    // Wspólne metody STL: contains (C++20), find, erase
    if (employees.contains(999))
    {
        employees.erase(999); // Usuwamy przypadkowo utworzony wpis
    }

    // Specyficzne dla C++17: extract (zmiana klucza bez realokacji pamięci)
    auto node = employees.extract(103);
    if (!node.empty())
    {
        node.key() = 100; // Możemy zmodyfikować klucz wyjętego węzła!
        employees.insert(std::move(node));
    }

    // Wspólne dla STL: iterowanie (klucze są automatycznie posortowane rosnąco)
    std::cout << "\nLista pracownikow (posortowana po ID):\n";
    for (const auto &[id, name] : employees)
    {
        std::cout << "  ID: " << id << " -> " << name << "\n";
    }

    // Specyficzne dla map: lower_bound (pierwszy element o kluczu >= 101)
    auto it = employees.lower_bound(101);
    if (it != employees.end())
    {
        std::cout << "Pierwszy pracownik z ID >= 101: " << it->second << "\n";
    }

    std::cout << "\n=== 2. DEMONSTRACJA std::priority_queue ===\n";
    std::priority_queue<Ticket> tickets;

    // Wstawianie elementów (push kopiuje, emplace konstruuje w miejscu)
    tickets.push({2, "Wymiana myszki"});
    tickets.emplace(10, "Awaria serwera produkcyjnego");
    tickets.emplace(5, "Brak dostepu do VPN");
    tickets.emplace(10, "Wyciek danych"); // Duplikaty priorytetów są dozwolone

    // Wspólne dla STL: size(), empty()
    std::cout << "Liczba zgloszen w kolejce: " << tickets.size() << "\n";

    // Specyficzne dla priority_queue: brak iteratorów, tylko top() i pop()
    std::cout << "Obsluga zgloszen wedlug priorytetu:\n";
    while (!tickets.empty())
    {
        // top() zwraca const referencję do największego elementu
        const Ticket &current = tickets.top();
        std::cout << "  [Priorytet " << current.priority << "] " << current.title << "\n";

        // pop() usuwa element ze szczytu (nic nie zwraca)
        tickets.pop();
    }

    // Przykład kolejki odwróconej (min-heap - najmniejszy element na szczycie)
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_pq;
    min_pq.push(30);
    min_pq.push(10);
    min_pq.push(20);
    std::cout << "\nSzczyt kolejki min-heap: " << min_pq.top() << "\n"; // Wypisze 10

    return 0;
}