#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

struct Name {
    string name;
    string gender;
    string meaning;
    int frequency; // умовна популярність
};

vector<Name> names = {
    {"Олександр", "чол", "захисник людей", 95},
    {"Софія", "жін", "мудрість", 98},
    {"Максим", "чол", "найбільший", 90},
    {"Анастасія", "жін", "воскресіння", 92},
    {"Дмитро", "чол", "присвячений Деметрі", 88},
    {"Вікторія", "жін", "перемога", 85},
    {"Артем", "чол", "здоровий", 87},
    {"Дарина", "жін", "дар", 86},
    {"Іван", "чол", "Бог милостивий", 80},
    {"Марія", "жін", "улюблена", 89}
};

void search_name(const string& query) {
    string lower = query;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    bool found = false;
    
    cout << "Результати пошуку за \"" << query << "\":\n";
    cout << string(50, '=') << "\n";
    
    for (const auto& n : names) {
        string name_lower = n.name;
        transform(name_lower.begin(), name_lower.end(), name_lower.begin(), ::tolower);
        if (name_lower.find(lower) != string::npos) {
            cout << n.name << " (" << n.gender << ")\n";
            cout << "  Значення: " << n.meaning << "\n";
            cout << "  Популярність: " << string(n.frequency/10, '⭐') << " (" << n.frequency << "%)\n\n";
            found = true;
        }
    }
    
    if (!found) cout << "Ім'я не знайдено.\n";
}

void random_name() {
    auto& n = names[random() % names.size()];
    cout << "Випадкове ім'я: " << n.name << "\n";
    cout << "  " << n.meaning << " (" << n.gender << ")\n";
}

int main() {
    cout << "БАЗА УКРАЇНСЬКИХ ІМЕН\n";
    cout << "Доступно: " << names.size() << " імен\n\n";
    
    while (true) {
        cout << "1. Пошук імені\n2. Випадкове ім'я\n3. ТОП-3\n4. Вихід\n";
        cout << "Виберіть: ";
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 1) {
            cout << "Введіть ім'я: ";
            string q;
            getline(cin, q);
            search_name(q);
        } else if (choice == 2) {
            random_name();
        } else if (choice == 3) {
            cout << "ТОП-3 популярних:\n";
            auto sorted = names;
            sort(sorted.begin(), sorted.end(), [](const Name& a, const Name& b) {
                return a.frequency > b.frequency;
            });
            for (int i = 0; i < 3 && i < sorted.size(); ++i) {
                cout << i+1 << ". " << sorted[i].name << " — " << sorted[i].frequency << "%\n";
            }
        } else if (choice == 4) {
            break;
        }
        cout << "\n";
    }
    
    return 0;
}
