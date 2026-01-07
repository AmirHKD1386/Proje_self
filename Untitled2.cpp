#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

const int MAX_STUDENTS = 100;
const int MAX_MEALS = 50;
const int MAX_RESERVATIONS = 500;
const int MAX_DAYS = 30;
const int MAX_FOODS_PER_MEAL = 10;

// ساختارها
struct Student {
    string username;
    string password;
    string fullName;
    double balance;
    bool firstLogin;
};

struct Meal {
    string name;
    double price;
    string type;
};

struct Reservation {
    string username;
    string date;
    string mealType;
    string mealName;
    double price;  // برای بازگشت پول
};

struct DailyMenu {
    string date;
    string breakfast[MAX_FOODS_PER_MEAL];
    int numBreakfast;
    string lunch[MAX_FOODS_PER_MEAL];
    int numLunch;
    string dinner[MAX_FOODS_PER_MEAL];
    int numDinner;
};

// متغیرهای جهانی
Student students[MAX_STUDENTS];
int numStudents = 0;

Meal allMeals[MAX_MEALS];
int numMeals = 0;

Reservation reservations[MAX_RESERVATIONS];
int numReservations = 0;

DailyMenu calendar[MAX_DAYS];
int numDays = 0;

string adminUsername = "admin";
string adminPassword = "admin123";

// تابع امن برای خواندن عدد صحیح
int readSafeInt() {
    int num;
    while (true) {
        cin >> num;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number: ";
        } else {
            cin.ignore(10000, '\n');
            return num;
        }
    }
}

// توابع پیدا کردن
int findStudent(string username) {
    for (int i = 0; i < numStudents; i++) {
        if (students[i].username == username) return i;
    }
    return -1;
}

int findMeal(string name) {
    for (int i = 0; i < numMeals; i++) {
        if (allMeals[i].name == name) return i;
    }
    return -1;
}

int findDay(string date) {
    for (int i = 0; i < numDays; i++) {
        if (calendar[i].date == date) return i;
    }
    return -1;
}

// تابع گزارش (برای حذف غذا)
void saveReport(string message) {
    ofstream file("report.txt", ios::app);
    file << message << "\n";
    file.close();
}

// غذاهای پیش‌فرض دانشگاهی
void addDefaultMeals() {
    if (numMeals > 0) return;  // فقط اگر هیچ غذایی نبود

    struct Meal defaults[] = {
        {"Omlet", 20000, "breakfast"},
        {"Nimro", 18000, "breakfast"},
        {"GhormeSabzi", 45000, "lunch"},
        {"Kabab", 60000, "lunch"},
        {"Jooje", 55000, "lunch"},
        {"ZereshkPolo", 50000, "lunch"},
        {"Macaroni", 30000, "dinner"},
        {"Cutlet", 40000, "dinner"},
        {"KukuSabzi", 35000, "dinner"},
        {"AdasPolo", 40000, "lunch"}
    };

    int count = 10;
    for (int i = 0; i < count; i++) {
        allMeals[numMeals] = defaults[i];
        numMeals++;
    }
    cout << "Default university meals added.\n";
}

// ------------------- توابع ادمین -------------------
void addNewStudent() {
    if (numStudents >= MAX_STUDENTS) {
        cout << "Maximum students reached!\n";
        return;
    }
    Student s;
    cout << "Enter username (student ID): ";
    getline(cin, s.username);
    if (findStudent(s.username) != -1) {
        cout << "Username already exists!\n";
        return;
    }
    cout << "Enter full name: ";
    getline(cin, s.fullName);
    s.balance = 0.0;
    s.password = "1234";
    s.firstLogin = true;
    students[numStudents] = s;
    numStudents++;
    cout << "Student added. Default password: 1234\n";
}

void deleteStudent() {
    cout << "Enter username to delete: ";
    string user;
    getline(cin, user);
    int idx = findStudent(user);
    if (idx == -1) {
        cout << "Student not found!\n";
        return;
    }
    for (int i = idx; i < numStudents - 1; i++) {
        students[i] = students[i + 1];
    }
    numStudents--;
    cout << "Student deleted.\n";
}

void addNewMeal() {
    if (numMeals >= MAX_MEALS) {
        cout << "Maximum meals reached!\n";
        return;
    }
    Meal m;
    cout << "Enter meal name: ";
    getline(cin, m.name);
    if (findMeal(m.name) != -1) {
        cout << "Meal already exists!\n";
        return;
    }
    cout << "Enter price: ";
    cin >> m.price;
    cin.ignore();
    cout << "Enter type (breakfast/lunch/dinner): ";
    getline(cin, m.type);
    allMeals[numMeals] = m;
    numMeals++;
    cout << "Meal added successfully!\n";
}

void deleteMeal() {
    cout << "Enter meal name to delete: ";
    string name;
    getline(cin, name);
    int mealIdx = findMeal(name);
    if (mealIdx == -1) {
        cout << "Meal not found!\n";
        return;
    }

    // بازگشت پول و حذف رزروها
    for (int i = 0; i < numReservations; i++) {
        if (reservations[i].mealName == name) {
            int stuIdx = findStudent(reservations[i].username);
            if (stuIdx != -1) {
                students[stuIdx].balance += reservations[i].price;
                cout << "Refunded " << reservations[i].price << " to " << reservations[i].username << "\n";
                saveReport("Refund " + to_string((int)reservations[i].price) + " to " + reservations[i].username + " (deleted meal: " + name + ")");
            }
            // حذف رزرو
            for (int j = i; j < numReservations - 1; j++) {
                reservations[j] = reservations[j + 1];
            }
            numReservations--;
            i--;  // دوباره چک شود
        }
    }

    // حذف غذا از لیست
    for (int i = mealIdx; i < numMeals - 1; i++) {
        allMeals[i] = allMeals[i + 1];
    }
    numMeals--;
    cout << "Meal deleted successfully.\n";
}

void addDayToCalendar() {
    if (numDays >= MAX_DAYS) {
        cout << "Maximum days reached!\n";
        return;
    }
    string date;
    cout << "Enter date (e.g. 1404-10-15): ";
    getline(cin, date);

    DailyMenu dm;
    dm.date = date;
    dm.numBreakfast = dm.numLunch = dm.numDinner = 0;

    // صبحانه
    cout << "How many breakfast meals? ";
    int cnt = readSafeInt();
    for (int i = 0; i < cnt && i < MAX_FOODS_PER_MEAL; i++) {
        cout << "Breakfast meal " << (i + 1) << " name: ";
        string mealName;
        getline(cin, mealName);
        if (findMeal(mealName) == -1) {
            cout << "Meal not found! Skipping.\n";
            i--;
            continue;
        }
        dm.breakfast[dm.numBreakfast] = mealName;
        dm.numBreakfast++;
    }

    // ناهار
    cout << "How many lunch meals? ";
    cnt = readSafeInt();
    for (int i = 0; i < cnt && i < MAX_FOODS_PER_MEAL; i++) {
        cout << "Lunch meal " << (i + 1) << " name: ";
        string mealName;
        getline(cin, mealName);
        if (findMeal(mealName) == -1) {
            cout << "Meal not found! Skipping.\n";
            i--;
            continue;
        }
        dm.lunch[dm.numLunch] = mealName;
        dm.numLunch++;
    }

    // شام
    cout << "How many dinner meals? ";
    cnt = readSafeInt();
    for (int i = 0; i < cnt && i < MAX_FOODS_PER_MEAL; i++) {
        cout << "Dinner meal " << (i + 1) << " name: ";
        string mealName;
        getline(cin, mealName);
        if (findMeal(mealName) == -1) {
            cout << "Meal not found! Skipping.\n";
            i--;
            continue;
        }
        dm.dinner[dm.numDinner] = mealName;
        dm.numDinner++;
    }

    int idx = findDay(date);
    if (idx != -1) {
        calendar[idx] = dm;
        cout << "Menu updated for " << date << "\n";
    } else {
        calendar[numDays] = dm;
        numDays++;
        cout << "Menu added for " << date << "\n";
    }
}

void viewReservationsForDay() {
    string date;
    cout << "Enter date: ";
    getline(cin, date);
    cout << "Reservations for " << date << ":\n";
    bool found = false;
    for (int i = 0; i < numReservations; i++) {
        if (reservations[i].date == date) {
            cout << reservations[i].username << " - " << reservations[i].mealType << " - " << reservations[i].mealName << "\n";
            found = true;
        }
    }
    if (!found) cout << "No reservations.\n";
}

// ------------------- توابع دانشجو -------------------
void viewMenu(string date) {
    int dayIdx = findDay(date);
    if (dayIdx == -1) {
        cout << "No menu for this date!\n";
        return;
    }
    DailyMenu& dm = calendar[dayIdx];
    cout << "Menu for " << date << ":\n";
    cout << "Breakfast (" << dm.numBreakfast << " options):\n";
    for (int i = 0; i < dm.numBreakfast; i++) cout << " - " << dm.breakfast[i] << "\n";
    cout << "Lunch (" << dm.numLunch << " options):\n";
    for (int i = 0; i < dm.numLunch; i++) cout << " - " << dm.lunch[i] << "\n";
    cout << "Dinner (" << dm.numDinner << " options):\n";
    for (int i = 0; i < dm.numDinner; i++) cout << " - " << dm.dinner[i] << "\n";
}

void reserveMeal(int stuIdx) {
    string date;
    cout << "Enter date: ";
    getline(cin, date);
    int dayIdx = findDay(date);
    if (dayIdx == -1) {
        cout << "This date is not open for reservation!\n";
        return;
    }

    string mealType;
    cout << "Enter meal type (breakfast/lunch/dinner): ";
    getline(cin, mealType);

    string* mealsList = nullptr;
    int mealsCount = 0;
    if (mealType == "breakfast") {
        mealsList = calendar[dayIdx].breakfast;
        mealsCount = calendar[dayIdx].numBreakfast;
    } else if (mealType == "lunch") {
        mealsList = calendar[dayIdx].lunch;
        mealsCount = calendar[dayIdx].numLunch;
    } else if (mealType == "dinner") {
        mealsList = calendar[dayIdx].dinner;
        mealsCount = calendar[dayIdx].numDinner;
    } else {
        cout << "Invalid meal type!\n";
        return;
    }

    if (mealsCount == 0) {
        cout << "No meals available for this type!\n";
        return;
    }

    cout << "Available meals:\n";
    for (int i = 0; i < mealsCount; i++) {
        cout << (i + 1) << ". " << mealsList[i] << " (Price: " << allMeals[findMeal(mealsList[i])].price << ")\n";
    }

    cout << "Choose number: ";
    int choice = readSafeInt();
    if (choice < 1 || choice > mealsCount) {
        cout << "Invalid choice!\n";
        return;
    }
    string chosenMeal = mealsList[choice - 1];
    double price = allMeals[findMeal(chosenMeal)].price;

    // چک رزرو تکراری برای همان وعده
    for (int i = 0; i < numReservations; i++) {
        if (reservations[i].username == students[stuIdx].username &&
            reservations[i].date == date &&
            reservations[i].mealType == mealType) {
            cout << "You already reserved for this meal type on this date!\n";
            return;
        }
    }

    // چک موجودی
    if (students[stuIdx].balance < price) {
        cout << "Not enough balance! Need " << price << ", you have " << students[stuIdx].balance << "\n";
        return;
    }

    // انجام رزرو
    students[stuIdx].balance -= price;
    Reservation r;
    r.username = students[stuIdx].username;
    r.date = date;
    r.mealType = mealType;
    r.mealName = chosenMeal;
    r.price = price;
    reservations[numReservations] = r;
    numReservations++;
    cout << "Reservation successful! Remaining balance: " << students[stuIdx].balance << "\n";
}

void cancelReservation(int stuIdx) {
    cout << "Your reservations:\n";
    int count = 0;
    for (int i = 0; i < numReservations; i++) {
        if (reservations[i].username == students[stuIdx].username) {
            count++;
            cout << count << ". " << reservations[i].date << " - " << reservations[i].mealType << " - " << reservations[i].mealName << "\n";
        }
    }
    if (count == 0) {
        cout << "No reservations to cancel.\n";
        return;
    }

    cout << "Choose number to cancel: ";
    int choice = readSafeInt();
    count = 0;
    for (int i = 0; i < numReservations; i++) {
        if (reservations[i].username == students[stuIdx].username) {
            count++;
            if (count == choice) {
                students[stuIdx].balance += reservations[i].price;
                cout << "Cancelled. Refunded " << reservations[i].price << ". New balance: " << students[stuIdx].balance << "\n";
                for (int j = i; j < numReservations - 1; j++) {
                    reservations[j] = reservations[j + 1];
                }
                numReservations--;
                return;
            }
        }
    }
    cout << "Invalid choice!\n";
}

void addBalance(int stuIdx) {
    cout << "Enter amount to add: ";
    double amount;
    cin >> amount;
    cin.ignore();
    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }
    students[stuIdx].balance += amount;
    cout << "Balance updated: " << students[stuIdx].balance << "\n";
}

void viewMyReservations(int stuIdx) {
    cout << "Your reservations:\n";
    bool found = false;
    for (int i = 0; i < numReservations; i++) {
        if (reservations[i].username == students[stuIdx].username) {
            cout << "- " << reservations[i].date << " " << reservations[i].mealType << " " << reservations[i].mealName << "\n";
            found = true;
        }
    }
    if (!found) cout << "No reservations.\n";
}

void changePassword(int stuIdx) {
    cout << "Enter new password: ";
    getline(cin, students[stuIdx].password);
    cout << "Password changed successfully.\n";
}

void studentMenu(int stuIdx) {
    while (true) {
        cout << "\n--- Student Menu ---\n";
        cout << "1. View menu for a date\n";
        cout << "2. Reserve meal\n";
        cout << "3. Cancel reservation\n";
        cout << "4. Add balance\n";
        cout << "5. View my reservations\n";
        cout << "6. Change password\n";
        cout << "7. Back to login\n";
        cout << "Your choice: ";

        int choice = readSafeInt();

        if (choice == 7) break;

        if (choice == 1) {
            string date;
            cout << "Enter date: ";
            getline(cin, date);
            viewMenu(date);
        } else if (choice == 2) {
            reserveMeal(stuIdx);
        } else if (choice == 3) {
            cancelReservation(stuIdx);
        } else if (choice == 4) {
            addBalance(stuIdx);
        } else if (choice == 5) {
            viewMyReservations(stuIdx);
        } else if (choice == 6) {
            changePassword(stuIdx);
        } else {
            cout << "Invalid choice!\n";
        }
    }
}

void adminMenu() {
    while (true) {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add new student\n";
        cout << "2. Delete student\n";
        cout << "3. Add new meal\n";
        cout << "4. Delete meal\n";
        cout << "5. Add/Edit daily menu\n";
        cout << "6. View reservations for a date\n";
        cout << "7. Back to login\n";
        cout << "Your choice: ";

        int choice = readSafeInt();

        if (choice == 7) break;

        if (choice == 1) addNewStudent();
        else if (choice == 2) deleteStudent();
        else if (choice == 3) addNewMeal();
        else if (choice == 4) deleteMeal();
        else if (choice == 5) addDayToCalendar();
        else if (choice == 6) viewReservationsForDay();
        else cout << "Invalid choice!\n";
    }
}

// ------------------- توابع ذخیره و بارگذاری -------------------
void loadUsers() {
    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "users.txt not found. Starting fresh.\n";
        return;
    }
    getline(file, adminUsername);
    getline(file, adminPassword);
    string line;
    if (getline(file, line)) {
        try { numStudents = stoi(line); } catch (...) { numStudents = 0; }
    }
    for (int i = 0; i < numStudents; i++) {
        getline(file, students[i].username);
        getline(file, students[i].password);
        getline(file, students[i].fullName);
        if (getline(file, line)) students[i].balance = stod(line);
        if (getline(file, line)) students[i].firstLogin = (line == "true");
    }
    file.close();
}

void saveUsers() {
    ofstream file("users.txt");
    file << adminUsername << "\n" << adminPassword << "\n" << numStudents << "\n";
    for (int i = 0; i < numStudents; i++) {
        file << students[i].username << "\n";
        file << students[i].password << "\n";
        file << students[i].fullName << "\n";
        file << students[i].balance << "\n";
        file << (students[i].firstLogin ? "true" : "false") << "\n";
    }
    file.close();
}

void loadMeals() {
    ifstream file("meals.txt");
    if (!file.is_open()) return;
    string line;
    if (getline(file, line)) {
        try { numMeals = stoi(line); } catch (...) { numMeals = 0; }
    }
    for (int i = 0; i < numMeals; i++) {
        getline(file, allMeals[i].name);
        if (getline(file, line)) allMeals[i].price = stod(line);
        getline(file, allMeals[i].type);
    }
    file.close();
}

void saveMeals() {
    ofstream file("meals.txt");
    file << numMeals << "\n";
    for (int i = 0; i < numMeals; i++) {
        file << allMeals[i].name << "\n" << allMeals[i].price << "\n" << allMeals[i].type << "\n";
    }
    file.close();
}

void loadCalendar() {
    ifstream file("calendar.txt");
    if (!file.is_open()) return;
    string line;
    if (getline(file, line)) {
        try { numDays = stoi(line); } catch (...) { numDays = 0; }
    }
    for (int i = 0; i < numDays; i++) {
        getline(file, calendar[i].date);
        if (getline(file, line)) calendar[i].numBreakfast = stoi(line);
        for (int j = 0; j < calendar[i].numBreakfast; j++) getline(file, calendar[i].breakfast[j]);
        if (getline(file, line)) calendar[i].numLunch = stoi(line);
        for (int j = 0; j < calendar[i].numLunch; j++) getline(file, calendar[i].lunch[j]);
        if (getline(file, line)) calendar[i].numDinner = stoi(line);
        for (int j = 0; j < calendar[i].numDinner; j++) getline(file, calendar[i].dinner[j]);
    }
    file.close();
}

void saveCalendar() {
    ofstream file("calendar.txt");
    file << numDays << "\n";
    for (int i = 0; i < numDays; i++) {
        file << calendar[i].date << "\n";
        file << calendar[i].numBreakfast << "\n";
        for (int j = 0; j < calendar[i].numBreakfast; j++) file << calendar[i].breakfast[j] << "\n";
        file << calendar[i].numLunch << "\n";
        for (int j = 0; j < calendar[i].numLunch; j++) file << calendar[i].lunch[j] << "\n";
        file << calendar[i].numDinner << "\n";
        for (int j = 0; j < calendar[i].numDinner; j++) file << calendar[i].dinner[j] << "\n";
    }
    file.close();
}

void loadReservations() {
    ifstream file("reservations.txt");
    if (!file.is_open()) return;
    string line;
    if (getline(file, line)) {
        try { numReservations = stoi(line); } catch (...) { numReservations = 0; }
    }
    for (int i = 0; i < numReservations; i++) {
        getline(file, reservations[i].username);
        getline(file, reservations[i].date);
        getline(file, reservations[i].mealType);
        getline(file, reservations[i].mealName);
        if (getline(file, line)) reservations[i].price = stod(line);
    }
    file.close();
}

void saveReservations() {
    ofstream file("reservations.txt");
    file << numReservations << "\n";
    for (int i = 0; i < numReservations; i++) {
        file << reservations[i].username << "\n";
        file << reservations[i].date << "\n";
        file << reservations[i].mealType << "\n";
        file << reservations[i].mealName << "\n";
        file << reservations[i].price << "\n";
    }
    file.close();
}

void loadAll() {
    loadUsers();
    loadMeals();
    addDefaultMeals();  // اگر فایل خالی بود، غذاهای پیش‌فرض اضافه می‌شود
    loadCalendar();
    loadReservations();
}

void saveAll() {
    saveUsers();
    saveMeals();
    saveCalendar();
    saveReservations();
}

// ------------------- برنامه اصلی -------------------
int main() {
    loadAll();

    while (true) {
        cout << "\n--- Login Menu ---\n";
        cout << "1. Login as Admin\n";
        cout << "2. Login as Student\n";
        cout << "3. Exit\n";
        cout << "Your choice: ";

        int choice = readSafeInt();

        if (choice == 3) {
            saveAll();
            cout << "Goodbye! Data saved.\n";
            break;
        }

        string username, password;
        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);

        if (choice == 1) {
            if (username == adminUsername && password == adminPassword) {
                cout << "Admin login successful!\n";
                adminMenu();
            } else {
                cout << "Wrong username or password!\n";
            }
        } else if (choice == 2) {
            int idx = findStudent(username);
            if (idx != -1 && students[idx].password == password) {
                cout << "Student login successful!\n";
                if (students[idx].firstLogin) {
                    cout << "First login! Enter new password: ";
                    getline(cin, students[idx].password);
                    students[idx].firstLogin = false;
                    cout << "Password changed.\n";
                }
                studentMenu(idx);
            } else {
                cout << "Wrong username or password!\n";
            }
        } else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}