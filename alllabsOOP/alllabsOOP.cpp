// alllabsOOP.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include "Classes.h"
#include <iostream>
#include <cmath>
#include <fstream>
#include <tuple>
#include <string>

// 1 lab function
unsigned checkDate(DATE date1, DATE date2) {
    if (date1.GetYear() > date2.GetYear()) {
        date1.Print('.');
        std::cout << " позже чем ";
        date2.Print('.');
        return 0;
    }
    else if (date1.GetYear() == date2.GetYear()) {
        if (date1.GetMonth() > date2.GetMonth()) {
            date1.Print('.');
            std::cout << " позже чем ";
            date2.Print('.');
            return 0;
        }
        else if (date1.GetMonth() == date2.GetMonth()) {
            if (date1.GetDay() > date2.GetDay()) {
                date1.Print('.');
                std::cout << " позже чем ";
                date2.Print('.');
                return 0;
            }
            else if (date1.GetDay() == date2.GetDay()) {
                std::cout << "Даты идентичны";
                return 0;
            }
            else {
                date2.Print('.');
                std::cout << " позже чем ";
                date1.Print('.');
                return 0;
            }
        }
        else {
            date2.Print('.');
            std::cout << " позже чем ";
            date1.Print('.');
            return 0;
        }
    }
    else {
        date2.Print('.');
        std::cout << " позже чем ";
        date1.Print('.');
        return 0;
    }
}

// 2 lab functions

int findBooks(LinkedList book) {
    unsigned int selected;
    std::cout << "Выберите год, за который требуется узнать количество выпущенных книг: ";
    std::cin >> selected;
    std::cout << "\nЗа выбранный год найдено " << book.findBook(selected) << " книги";
    return 1;
}

int sortByFamilyBooks(LinkedList*& head) {
    std::cout << "Авторы отсортированы по алфавиту" << std::endl;

    head->sortByFamily(head);

    LinkedList* current = head;

    while (current != nullptr) {
        current->getAuthor().print();
        std::cout << std::endl;

        current = current->getNext();
    }

    return 1;
}

int lab1() {
    DATE date1, date2;
    unsigned dd, mm, yy;
    std::cout << "Введите первую дату:\n";
    std::cout << "Введите день: ";
    std::cin >> dd;
    std::cout << "Введите месяц: ";
    std::cin >> mm;
    std::cout << "Введите год: ";
    std::cin >> yy;
    if (date1.SetDATE(dd, static_cast<month>(mm), yy) == 1)
    {
        std::cout << "Первая дата: ";
        date1.Print('.');
        std::cout << std::endl;
    }
    else
    {
        std::cout << "Некорректная дата\n";
        return 0;
    }

    std::cout << "\nВведите вторую дату:\n";
    std::cout << "Введите день: ";
    std::cin >> dd;
    std::cout << "Введите месяц: ";
    std::cin >> mm;
    std::cout << "Введите год: ";
    std::cin >> yy;
    if (date2.SetDATE(dd, static_cast<month>(mm), yy) == 1)
    {
        std::cout << "Вторая дата: ";
        date2.Print('.');
        std::cout << std::endl;
    }
    else
    {
        std::cout << "Некорректная дата\n";
        return 0;
    }
    checkDate(date1, date2);

    std::cin.get();
}

int lab2() {
    LinkedList book1(Book("Пушкин", "Евгений Онегин", 1833, 5));
    LinkedList book2(Book("Толстой", "Война и мир", 1869, 10));
    LinkedList book3(Book("Достоевский", "Преступление и наказание", 1866, 7));
    LinkedList book4(Book("Пушкин", "Капитанская дочка", 1836, 4));
    LinkedList book5(Book("Толстой", "Анна Каренина", 1878, 6));
    LinkedList book6(Book("Гоголь", "Мёртвые души", 1842, 3));
    LinkedList book7(Book("Тургенев", "Отцы и дети", 1862, 8));
    LinkedList book8(Book("Чехов", "Вишнёвый сад", 1904, 2));
    LinkedList book9(Book("Булгаков", "Мастер и Маргарита", 1967, 9));
    LinkedList book10(Book("Грибоедов", "Горе от ума", 1825, 5));

    book1.setNext(&book2);
    book2.setNext(&book3);
    book3.setNext(&book4);
    book4.setNext(&book5);
    book5.setNext(&book6);
    book6.setNext(&book7);
    book7.setNext(&book8);
    book8.setNext(&book9);
    book9.setNext(&book10);
    LinkedList* head = &book1;


    int number = 0;
    std::cout << "Выберите действие, которым хотите воспользоваться: " << std::endl;
    std::cout << "Для поиска книг введите - 1" << std::endl;
    std::cout << "Для сортировки данных по фамилиям введите - 2" << std::endl;
    std::cout << "Для завершения программы введите - 0" << std::endl;

    std::cin >> number;

    if (number == 1) {
        findBooks(book1);
    }
    else if (number == 2) {
        sortByFamilyBooks(head);
    }
    else if (number == 0) {
        return 1;
    }
    else {
        lab2();
    }
}

// 3 lab

int lab3() {
    int n;
    std::cout << "Введите количество точек: " << std::endl;
    std::cin >> n;
    Point* arr = new Point[n];

    std::cout << "Введите ниже координаты точек и их вес" << std::endl;

    //arr[0] = Point(10, 2);
    //arr[1] = Point(20, 3);
    //arr[2] = Point(40, 5);
    for (int i = 0; i < n; i++) {
        int cord = 0, weight = 0;
        std::cout << "Точка " << i << " с координатой: " << std::endl;
        std::cin >> cord;
        std::cout << "Ее вес: " << std::endl;
        std::cin >> weight;
        arr[i] = Point(cord, weight);
    }

    int up = 0, down = 0, condition = 0;

    for (int i = 0; i < n; i++) {
        up += arr[i].getX() * arr[i].getP();
        down += arr[i].getP();
    }

    condition = up / down;

    int checkpoint;
    int prenum = arr[0].getX();
    for (int i = 0; i < n; i++) {
        int number = abs(arr[i].getX() - condition);
        if (number < prenum) {
            prenum = number;
            checkpoint = i;
        }
    }

    std::cout << "Ближайшая к центру точка с координатами: " << arr[checkpoint].getX() << std::endl;
    delete[] arr;

    return 0;
}

// 4 lab
int lab4() {
    DATE4lab date;
    Datetime datetime;

    date.SetDate(15, 5, 2026);
    datetime.SetDateTime(20, 11, 2026, 14, 30, 45);

    Interaction* obj;

    obj = &date;

    obj->Print('.');

    // приведение DATE к Datetime
    Datetime* dt = dynamic_cast<Datetime*>(obj);

    if (dt != nullptr) {
        std::cout << "\nОбъект Datetime";
    }
    else {
        std::cout << "\nОбъект НЕ Datetime";
    }

    std::cout << "\n\n";


    obj = &datetime;

    obj->Print('.');

    // приведение Datetime к Datetime
    dt = dynamic_cast<Datetime*>(obj);

    if (dt != nullptr) {
        std::cout << "\nОбъект Datetime";
        std::cout << "\nПреобразование прошло успешно";
    }
    else {
        std::cout << "\nОбъект НЕ Datetime";
    }
    std::cout << std::endl;
    system("pause");

    return 0;
}

// 5lab 
unsigned checkDate5lab(DATE5lab date1, DATE5lab date2) {
    if (date1 == date2) {
        date1.Print();
        std::cout << " и ";
        date2.Print();
        std::cout << " даты идентичны" << std::endl;
        return 0;
    }
    else if (date1 < date2) {
        date1.Print();
        std::cout << " раньше чем ";
        date2.Print();
        std::cout << std::endl;
        return 1;
    }
    else {
        date2.Print();
        std::cout << " раньше чем ";
        date1.Print();
        std::cout << std::endl;
        return 2;
    }
}

int lab5() {
    DATE5lab date1, date2;
    unsigned dd, mm, yy;
    std::cout << "Введите первую дату:\n";
    std::cout << "Введите день: ";
    std::cin >> dd;
    std::cout << "Введите месяц: ";
    std::cin >> mm;
    std::cout << "Введите год: ";
    std::cin >> yy;
    if (date1.SetDATE(dd, static_cast<month>(mm), yy) == 1)
    {
        std::cout << "Первая дата: ";
        date1.Print();
        std::cout << std::endl;
    }
    else
    {
        std::cout << "Некорректная дата\n";
        return 0;
    }

    std::cout << "\nВведите вторую дату:\n";
    std::cout << "Введите день: ";
    std::cin >> dd;
    std::cout << "Введите месяц: ";
    std::cin >> mm;
    std::cout << "Введите год: ";
    std::cin >> yy;
    if (date2.SetDATE(dd, static_cast<month>(mm), yy) == 1)
    {
        std::cout << "Вторая дата: ";
        date2.Print();
        std::cout << std::endl;
    }
    else
    {
        std::cout << "Некорректная дата\n";
        return 0;
    }
    checkDate5lab(date1, date2);

    std::cin.get();
}

// 6lab

int lab6() {
    int N;

    std::cout << "Введите длину массива: ";
    std::cin >> N;

    Lab<int> intClass(N);

    std::cout << "Работа с массивом целых чисел: ";
    std::cout << std::endl;

    intClass.Input();
    intClass.checkCondition();
    intClass.Print();

    Lab<double> doubleClass(N);

    std::cout << "Работа с массивом вещественных чисел: ";
    std::cout << std::endl;

    doubleClass.Input();
    doubleClass.checkCondition();
    doubleClass.Print();


    std::cin.get();
    return 0;
}

// 7 lab

int Switch(std::ostream& out, int sys, int num) {
    if (sys < 2 || sys > 36) {
        out << "Система счисления должна быть от 2 до 36";
        return 0;
    }

    const std::string digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int n = num;

    std::string res;

    do {
        int check = n % sys;
        res = digits[check] + res;
        n /= sys;
    } while (n > 0);


    out << res;

    return 1;
}

void PrintData(std::ostream& out, int i2, int i1, char c2, char c21, float f) {
    out << std::setfill('*');
    out << std::oct;

    out << std::setw(6) << i2 << std::endl;
    out << std::setw(6) << i1 << std::endl;

    out << std::dec;

    out << std::setw(6) << c2 << std::endl;
    out << std::setw(6) << c21 << std::endl;

    out << std::fixed;

    out << std::setw(6) << std::setprecision(2) << f << std::endl;
    out << std::setw(6) << std::setprecision(4) << f << std::endl;
    out << std::setw(6) << std::setprecision(3) << f << std::endl;
}

void PrintData(std::ostream& out, conditionClass check) {
    out << std::setfill('*');
    out << std::oct;

    auto [i2, i1, c2, c21, f] = check.getValues();

    out << std::setw(6) << i2 << std::endl;
    out << std::setw(6) << i1 << std::endl;

    out << std::dec;

    out << std::setw(6) << c2 << std::endl;
    out << std::setw(6) << c21 << std::endl;

    out << std::fixed;

    out << std::setw(6) << std::setprecision(2) << f << std::endl;
    out << std::setw(6) << std::setprecision(4) << f << std::endl;
    out << std::setw(6) << std::setprecision(3) << f << std::endl;
}

int lab7() {
    DATE7lab date1, date2;
    std::cout << "Введите первую дату:\n";
    date1 >> std::cin;

    std::cout << "Первая дата: ";
    date1 << std::cout;

    std::cout << "\nВведите вторую дату:\n";
    date2 >> std::cin;

    std::cout << "Вторая дата: ";
    date2 << std::cout;
    int num, sys;
    std::cout << "Введите число: " << std::endl;
    std::cin >> num;
    std::cout << "Введите систему счисления: " << std::endl;
    std::cin >> sys;

    Switch(std::cout, sys, num);

    std::cout << std::endl << "Задание 2, ввод f i1 c2 i2 c2" << std::endl;
    float f;
    int i1, i2;
    char c2, c21;
    std::cin >> f >> i1 >> c2 >> i2 >> c21;

    conditionClass check;
    check.setValues(i2, i1, c2, c21, f);

    std::cout << std::endl << "вывод i2 i1 c1 c2 f в 8-ричной системе, ширина вывода 6" << std::endl;

    PrintData(std::cout, check);

    std::fstream file;
    file.open("condition.txt", std::ios::in | std::ios::out);

    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла\n";
        return 1;
    }

    PrintData(file, i2, i1, c2, c21, f);

    std::cin.get();
    return 0;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::cout << "Это все лабораторные работы по ООП за 5 семестр, выберите интересующую (1-7)" << std::endl;
    std::cout << "Выход из программы - 0. Введите нужное число: " << std::endl;
    int num;
    std::cin >> num;
    switch (num) {
    case 1:
        lab1();
        break;
    case 2:
        lab2();
        break;
    case 3:
        lab3();
        break;
    case 4:
        lab4();
        break;
    case 5:
        lab5();
        break;
    case 6:
        lab6();
        break;
    case 7:
        lab7();
        break;
    case 0:
        std::cin.get();
        return 0;
    default: 
        std::cout << "Такой лабораторной не существует, выберите другую" << std::endl;
        main();
    }
    
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
