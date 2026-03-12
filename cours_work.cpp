#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype> 
#include <limits>

using namespace std;

void clearScreen() {
    cout << "\033[2J\033[H" << flush;
}

struct Package {
    int id;
    string type;          
    string country;       
    string transport;     
    int days;            
    string food;          
    float price;          
};

const int max_packages = 100;
Package packages[max_packages];
int package_count = 0;

void loadDataFromFile(const string &filename){
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл: " << filename << endl;
        return;
    }
    string line;
    int i = 0;
    while(getline(file,line) && i < max_packages){
        stringstream ss(line);
        string value;
        getline(ss,value, ',');
        try {
            packages[i].id = stoi(value);
        } catch (...) {
            packages[i].id = 0;
        }
        getline(ss,packages[i].type,',');
        getline(ss,packages[i].country,',');
        getline(ss,packages[i].transport,',');
        getline(ss,value, ',');
        try {
            packages[i].days = stoi(value);
        } catch (...) {
            packages[i].days = 0;
        }
        getline(ss, packages[i].food, ',');
        getline(ss,value,',');
        try {
            packages[i].price = stof(value);
        } catch (...) {
            packages[i].price = 0.0f;
        }
        i++;
    }
    package_count = i;
    file.close();

}

void saveDataToFile(const string &filename){
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл: " << filename << endl;
        return;
    }
    for(int i = 0; i < package_count; i++){
        file << packages[i].id << ","
            << packages[i].type << ","
            << packages[i].country << ","
            << packages[i].transport << ","
            << packages[i].days << ","
            << packages[i].food << ","
            << packages[i].price << endl;
    }
    file.close();
}

void displayAllPackages(){
    if (package_count == 0){
        cout << "Нет доступных путевок" << endl;
        return;
    }
    cout << endl;
    cout << "Вывод всех путевок" << endl;
    for(int i = 0;i < package_count; i++){
        cout << "ID: " << packages[i].id << endl;
        cout << "Тип: " << packages[i].type << endl;
        cout << "Страна: " << packages[i].country << endl;
        cout << "Транспорт: " << packages[i].transport << endl;
        cout << "Дней: " << packages[i].days << endl;
        cout << "Питание: " << packages[i].food << endl;
        cout << "Стоимость: " << packages[i].price << endl;
        cout << "-----------------------" << endl;
    }
}
void addPackage(){
    if (package_count >= max_packages){
        cout << "Нет больше мест для путевок" << endl;
        return;
    }
    cout << endl;
    cout << "Введите данные для новой путевки:" << endl;

    cout << "ID: ";
    while (!(cin >> packages[package_count].id)) {
        cout << "Некорректный ввод. Пожалуйста, введите числовое значение для ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Тип путевки: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, packages[package_count].type);

    cout << "Страна: ";
    getline(cin, packages[package_count].country);

    cout << "Транспорт: ";
    getline(cin, packages[package_count].transport);

    cout << "Количество дней: ";
    while (!(cin >> packages[package_count].days)|| packages[package_count].days < 0) {
        cout << "Некорректный ввод. Пожалуйста, введите числовое значение для количества дней: " << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Питание: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, packages[package_count].food);

    cout << "Стоимость: ";
    while (!(cin >> packages[package_count].price) || packages[package_count].price < 0) {
        cout << "Некорректный ввод. Пожалуйста, введите верное числовое значение для стоимости: " << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    package_count++;
    cout << endl;
    cout << "Путевка успешно добавлена" << endl;
}
void deletePackage(int id){
    int index_delete = -1;
    for (int i = 0; i < package_count; i++){
        if (packages[i].id == id){
            index_delete = i;
            break;
        }
    }
    if (index_delete == -1){
        cout << "По этому ID путевка не найдена" << endl;
        return;
    }
    for (int i = index_delete; i < package_count - 1;i++){
        packages[i]= packages[i+1];
    }
    package_count--;
    cout << endl;
    cout << "Путевка успешно удалена" << endl;
}
void editPackage(int id){
     for (int i = 0; i < package_count; i++) {
        if (packages[i].id == id) {
            cout << endl;
            cout << "Редактирование путевки с ID " << id << endl;

            cout << "Новый тип путевки: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, packages[i].type);

            cout << "Новая страна: ";
            getline(cin, packages[i].country);

            cout << "Новый транспорт: ";
            getline(cin, packages[i].transport);

            cout << "Новое количество дней: ";
            while (!(cin >> packages[i].days )|| packages[i].days < 0) {
                cout << "Некорректный ввод. Пожалуйста, введите верное числовое значение для дней: "<< endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << "Новое питание: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, packages[i].food);

            cout << "Новая стоимость: ";
            while (!(cin >> packages[i].price)|| packages[i].price < 0) {
                cout << "Некорректный ввод. Пожалуйста, введите числовое значение для стоимости: " << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << endl;
            cout << "Путевка успешно отредактирована!" << endl;
            return;
        }
    }
    cout << endl;
    cout << "Путевка с ID " << id << " не найдена." << endl;
}
void searchPackages() {
    string searchTerm;
    cout << endl;
    cout << "Введите поисковый запрос: ";
    getline(cin, searchTerm);
    cout << endl;
    cout << "Результаты поиска:" << endl;
    bool found = false;
    for (int i = 0; i < package_count; i++) {
        if (packages[i].country.find(searchTerm) != string::npos ||
            packages[i].type.find(searchTerm) != string::npos ||
            packages[i].transport.find(searchTerm) != string::npos ||
            packages[i].food.find(searchTerm) != string::npos) {
            cout << endl;
            cout << "ID: " << packages[i].id << endl;
            cout << "Тип: " << packages[i].type << endl;
            cout << "Страна: " << packages[i].country << endl;
            cout << "Транспорт: " << packages[i].transport << endl;
            cout << "Дней: " << packages[i].days << endl;
            cout << "Питание: " << packages[i].food << endl;
            cout << "Стоимость: " << packages[i].price << endl;
            cout << "-----------------------" << endl;
            found = true;
        }
    }
    if (!found) {
        cout << endl;
        cout << "Ничего не найдено по запросу: " << searchTerm << endl;
    }
}

void sortPackagesByPrice() {
    for (int i = 0; i < package_count - 1; i++) {
        for (int j = 0; j < package_count - i - 1; j++) {
            if (packages[j].price > packages[j + 1].price) {
                Package temp = packages[j];
                packages[j] = packages[j + 1];
                packages[j + 1] = temp;
            }
        }
    }
    cout << "Путевки отсортированы по цене " << endl;
    displayAllPackages();
}
void displayPackagesByTypeAndPriceAndCountry(string type, float maxPrice, string country) {
    int count = 0;
    for (int i = 0; i < package_count; i++) {
        if (packages[i].type == type && packages[i].price <= maxPrice && packages[i].country == country) {
            count++;
        }
    }

    if (count == 0) {
        cout << endl;
        cout << "Нет путевок типа " << type << " стоимостью не более " << maxPrice << " в стране " << country << "." << endl;
        return;
    }

    Package filteredPackages[max_packages];
    int index = 0;
    for (int i = 0; i < package_count; i++) {
        if (packages[i].type == type && packages[i].price <= maxPrice && packages[i].country == country) {
            filteredPackages[index] = packages[i];
            index++;
        }
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (filteredPackages[j].price < filteredPackages[j + 1].price) { 
                Package temp = filteredPackages[j];
                filteredPackages[j] = filteredPackages[j + 1];
                filteredPackages[j + 1] = temp;
            }
        }
    }
    cout << endl;
    cout << "Путевки типа " << type << " стоимостью не более " << maxPrice << " в стране " << country << " (в порядке убывания стоимости):" << endl;
    for (int i = 0; i < count; i++) {
        cout << endl;
        cout << "ID: " << filteredPackages[i].id << endl;
        cout << "Тип: " << filteredPackages[i].type << endl;
        cout << "Страна: " << filteredPackages[i].country << endl;
        cout << "Транспорт: " << filteredPackages[i].transport << endl;
        cout << "Дней: " << filteredPackages[i].days << endl;
        cout << "Питание: " << filteredPackages[i].food << endl;
        cout << "Стоимость: " << filteredPackages[i].price << endl;
        cout << "-----------------------" << endl;
    }
}

void AdminApp(int choice){
    do {
        cout << "\nМеню Администратора:" << endl;
        cout << "1. Показать все путевки" << endl;
        cout << "2. Добавить путевку" << endl;
        cout << "3. Удалить путевку" << endl;
        cout << "4. Редактировать путевку" << endl;
        cout << "5. Поиск путевок(по стране, по типу питания, типи отдыха или типе транспорта)" << endl;
        cout << "6. Сортировать путевки по цене" << endl;
        cout << "7. Вывести путевки по типу, цене и стране" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        while (!(cin >> choice)) {
            cout << "Некорректный ввод. Пожалуйста, введите число: ";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        switch (choice) {
            case 1:
                clearScreen();
                displayAllPackages();
                break;
            case 2:
                clearScreen();
                addPackage();
                break;
            case 3: {
                clearScreen();
                int id_del;
                cout << endl;
                cout << "Какую из путевок вы хотите удалить?" << endl;
                displayAllPackages();
                cout << "Введите ID путевки для удаления: ";
                while (!(cin >> id_del)) {
                    cout << "Некорректный ввод. Пожалуйста, введите числовое значение для ID: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                deletePackage(id_del);
                break;

            }
            case 4: {
                clearScreen();
                displayAllPackages();
                int id_edit;
                cout << endl;
                cout << "Введите ID путевки для редактирования: ";
                while (!(cin >> id_edit)) {
                    cout << "Некорректный ввод. Пожалуйста, введите числовое значение для ID: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                editPackage(id_edit);
                break;
            }
            case 5:
                clearScreen();
                searchPackages();
                break;
            case 6:
                clearScreen();
                sortPackagesByPrice();
                break;
            case 7: {
                clearScreen();
                string type, country;
                float maxPrice;
                cout << endl;
                cout << "Введите тип путевки: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin,type);
                cout << "Введите максимальную цену: ";
                while (!(cin >> maxPrice)) {
                    cout << "Некорректный ввод. Пожалуйста, введите число для цены: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                cout << "Введите страну: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, country);
                displayPackagesByTypeAndPriceAndCountry(type, maxPrice, country);
                break;
            }
            case 0:
                clearScreen();
                cout << "Выход из программы." << endl;
                break;
            default:
                clearScreen();
                cout << endl;
                cout << "Неверный выбор. Попробуйте еще раз." << endl;
                break;
                }
        } while (choice != 0);
}
void UserApp(int choice){
    do {
            cout << "\nМеню Пользователя:" << endl;
            cout << "1. Показать все путевки" << endl;
            cout << "2. Поиск путевок(по стране, по типу питания, по типу отдыха или по транспорту)" << endl;
            cout << "3. Сортировать путевки по цене" << endl;
            cout << "4. Вывести путевки по типу, цене и стране" << endl;
            cout << "0. Выход" << endl;
            cout << "Выберите действие: ";
            while (!(cin >> choice)) {
                cout << "Некорректный ввод. Пожалуйста, введите число: ";
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            switch (choice) {
                case 1:
                    clearScreen();
                    displayAllPackages();
                    break;
                case 2:
                    clearScreen();
                    searchPackages();
                    break;
                case 3:
                    clearScreen();
                    sortPackagesByPrice();
                    break;
                case 4: {
                    clearScreen();
                    string type, country;
                    float maxPrice;
                    cout << endl;
                    cout << "Введите тип путевки: ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(cin,type);
                    cout << "Введите максимальную цену: ";
                    while (!(cin >> maxPrice)) {
                        cout << "Некорректный ввод. Пожалуйста, введите число для цены: ";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                    cout << "Введите страну: ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(cin, country);
                    displayPackagesByTypeAndPriceAndCountry(type, maxPrice, country);
                    break;
                }
                case 0:
                    clearScreen();
                    cout << "Выход из программы." << endl;
                    break;
                default:
                    clearScreen();
                    cout << endl;
                    cout << "Неверный выбор. Попробуйте еще раз." << endl;
                    break;
                }
        } while (choice != 0);
}
int main() {
    string filename = "cours_work_file.txt";
    loadDataFromFile(filename);
    cout << "Это программа по подбору туристических путевок" << endl;

    int worker;
    int choice = 0 ;
    do {
        cout << endl;
        cout << "Выберите ваш тип работы с приложением: " << endl;
        cout << "1.Администратор" << endl;
        cout << "2.Пользователь" << endl;
        cout << "0.Выход" << endl;
        cout << "Выберите действие: ";

        if (!(cin >> worker)) {
            clearScreen(); 
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << endl << "Некорректный ввод. Пожалуйста, введите число 1, 2 или 0." << endl;
            worker = -1; 
        } else {
            if (worker != 0 && worker != 1 && worker != 2) {
                cout << endl << "Пожалуйста, введите 1, 2 или 0." << endl;
            }
        }
    } while (worker != 0 && worker != 1 && worker != 2);

    switch(worker){
        case 1:
            clearScreen();
            AdminApp(choice);
            break;
        case 2:
            clearScreen();
            UserApp(choice);
            break;
        default:
            clearScreen();
            cout <<"Выход из программы" << endl;
            break;
    }

    saveDataToFile(filename); 

    return 0;
}
