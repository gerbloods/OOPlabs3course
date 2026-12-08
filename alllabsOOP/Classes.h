#pragma once
#pragma once
#include <iostream>
#include <iomanip>
#include <vector>

// 1 labs
enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, oct, nov, dec };
class DATE {
    private:
        unsigned dd;
        month mm;
        unsigned yy;
        char format;
    public:
        DATE() : dd(1), mm(jan), yy(1), format('.') {} /*12 Инициализация датой 01.01.0001 +*/

        void Print(char smb) {
            char sep = (smb == '\0') ? this->format : smb;
            std::cout << std::setfill('0') << std::setw(2) << dd << sep << std::setw(2) << static_cast<unsigned>(mm) << sep << std::setw(4) << yy;
        }

        unsigned Valid(unsigned dd, month mm, unsigned yy) {
            if (dd > 31 || dd == 0) return 0;
            if (mm > 12) return 0;
            if (mm == feb) {
                if (yy % 400 == 0 || (yy % 4 == 0 && yy % 100 != 0))
                {
                    if (dd > 29)
                        return 0;
                }
                else {
                    if (dd > 28)
                        return 0;
                }
            }
            if (mm == apr || mm == jun || mm == sep || mm == nov) {
                if (dd > 30) return 0;
            }
            return 1;
        }

        unsigned SetDATE(unsigned dd, month mm, unsigned yy) {
            if (DATE::Valid(dd, mm, yy) == 1) {
                this->dd = dd;
                this->mm = mm;
                this->yy = yy;
                return 1;
            }
            else return 0;
        }

        unsigned GetYear() {
            return (this->yy);
        }
        unsigned GetMonth() {
            return (this->mm);
        }
        unsigned GetDay() {
            return (this->dd);
        }
};


// 2 labs

#pragma once
#include <string>
#include <iostream>

//using std::string;

class String {
private:
	char* data;
public:

	String();
	String(const char* str);
	String(const String& other);
	String& operator=(const String& other);
	~String() {
		delete[] this->data;
	}
	bool operator>(const String& other) {
		return strcmp(this->data, other.data) > 0;
	}

	void print();
};

String::String() {
	this->data = new char[1];
	this->data[0] = '\0';
}


String::String(const char* str) {
	data = new char[strlen(str) + 1];
	for (int i = 0; i < strlen(str); i++) {
		this->data[i] = str[i];
	}
	this->data[strlen(str)] = '\0';
}

String::String(const String& other) {
	data = new char[strlen(other.data) + 1];
	for (int i = 0; i < strlen(other.data); i++) {
		this->data[i] = other.data[i];
	}
	this->data[strlen(other.data)] = '\0';
}

String& String::operator=(const String& other) {
	delete[] this->data;
	this->data = new char[strlen(other.data) + 1];

	for (int i = 0; i < strlen(other.data); i++) {
		this->data[i] = other.data[i];
	}

	this->data[strlen(other.data)] = '\0';

	return *this;
}

void String::print() {
	std::cout << this->data;
}


//Список записей со следующей структурой полей : автор, название книги, год издания, количество экземпляров.
// Вывести количество книг заданного года издания.


class Book {
	private:
		String author;
		String name;
		unsigned int year;
		unsigned int count;

	public:

		Book() {
			this->author = "";
			this->name = "";
			this->year = 0;
			this->count = 0;
		}

		Book(String author, String name, unsigned int year, unsigned int count)
		{
			this->author = author;
			this->name = name;
			this->year = year;
			this->count = count;
		}


		String getAuthor() {
			return this->author;
		}

		String getName() {
			return this->name;
		}

		unsigned int getYear() {
			return this->year;
		}

		unsigned int getCount() {
			return this->count;
		}

};

class LinkedList {
	private:
		Book book;
		LinkedList* next;
	public:

		LinkedList(Book book) {
			this->book = book;
			this->next = nullptr;
		}

		void setNext(LinkedList* next) {
			this->next = next;
		}
		String getAuthor() {
			return this->book.getAuthor();
		}

		LinkedList* getNext() {
			return this->next;
		}

		unsigned int findBook(unsigned int year) {
			unsigned int result = 0;
			LinkedList* current = this;

			while (current != nullptr) {
				if (year == current->book.getYear()) {
					result += current->book.getCount();
				}
				current = current->next;
			}
			return result;
		}

		void sortByFamily(LinkedList*& head) {
			bool swapped;

			do {
				swapped = false;

				LinkedList* current = head;
				LinkedList* previous = nullptr;

				while (current != nullptr && current->next != nullptr) {
					LinkedList* next = current->next;
					if (current->book.getAuthor() > next->book.getAuthor()) {
						LinkedList* afterNext = next->next;
						next->next = current;
						current->next = afterNext;
						if (previous == nullptr) {
							head = next;
						}
						else {
							previous->next = next;
						}
						previous = next;
						current = current->next;

						swapped = true;
					}
					else {
						previous = current;
						current = current->next;
					}
				}

			} while (swapped);
		}
};

// 3 lab

class Point {
private:
	int m_x;
	int m_p;

public:

	Point() : m_x(0), m_p(0) {}

	Point(int x, int p) {
		this->m_x = x;
		this->m_p = p;
	}

	int getX() {
		return this->m_x;
	}

	int getP() {
		return this->m_p;
	}
};

class TaskPoint {
private:
	int* m_x;
	int m_n;

public:
	TaskPoint(int n) {
		this->m_n = n;
		m_x = new int[n + 1];
	}

	void input() {
		for (int i = 0; i <= m_n; i++) {
			std::cin >> m_x[i];
		}
	}

	void findIndexes() {
		bool found = false;

		for (int i = 1; i <= m_n; i++) {
			int left = m_n - i;
			int right = m_n - i + 1;

			if (m_x[m_n - i] < m_x[i - 1] && m_x[i - 1] < m_x[m_n - i + 1]) {
				std::cout << i << " итерация " << "left: " << m_x[m_n - i] << " текущее " << m_x[i - 1] << " right: " << m_x[m_n - i + 1] << std::endl;


				found = true;
			}
		}

		if (!found) {
			std::cout << "Подходящих элементов нет";
		}

		std::cout << std::endl;
	}

	~TaskPoint() {
		delete[] m_x;
	}
};

// 4 lab


class Interaction {
public:
	virtual void Print(char smb) const = 0;

	virtual ~Interaction() = default;
};


class DATE4lab : public Interaction {
private:
	unsigned dd;
	month mm;
	unsigned yy;

public:
	DATE4lab() : dd(1), mm(jan), yy(1) {}

	bool Valid(unsigned dd, unsigned mm, unsigned yy) const {
		if (dd == 0 || dd > 31) return false;

		if (mm < jan || mm > dec) return false;

		if (mm == feb) {
			bool leapYear = (yy % 400 == 0) ||
				(yy % 4 == 0 && yy % 100 != 0);

			if (leapYear && dd > 29) return false;
			if (!leapYear && dd > 28) return false;
		}

		if (mm == apr || mm == jun ||
			mm == sep || mm == nov) {
			if (dd > 30) return false;
		}

		return true;
	}

	bool SetDate(unsigned dd, unsigned mm, unsigned yy) {
		if (!Valid(dd, mm, yy)) return false;

		this->dd = dd;
		this->mm = static_cast<month>(mm);
		this->yy = yy;

		return true;
	}

	unsigned GetYear() const {
		return yy;
	}

	unsigned GetMonth() const {
		return static_cast<unsigned>(mm);
	}

	unsigned GetDay() const {
		return dd;
	}

	void Print(char smb) const override {
		char sep = (smb == '\0') ? '.' : smb;

		std::cout
			<< std::setfill('0')
			<< std::setw(2) << dd
			<< sep
			<< std::setw(2) << mm
			<< sep
			<< std::setw(4) << yy;
	}
};


class Datetime : public DATE4lab {
private:
	unsigned hours;
	unsigned minutes;
	unsigned seconds;

public:
	Datetime() : hours(0), minutes(0), seconds(0) {}

	bool ValidTime(unsigned hours, unsigned minutes,
		unsigned seconds) const {
		if (hours >= 24) return false;
		if (minutes >= 60) return false;
		if (seconds >= 60) return false;

		return true;
	}

	bool ValidDateTime(unsigned dd, unsigned mm, unsigned yy,
		unsigned hours, unsigned minutes,
		unsigned seconds) const {

		return DATE4lab::Valid(dd, mm, yy) &&
			ValidTime(hours, minutes, seconds);
	}

	bool SetDateTime(unsigned dd, unsigned mm, unsigned yy,
		unsigned hours, unsigned minutes,
		unsigned seconds) {

		if (!ValidDateTime(dd, mm, yy,
			hours, minutes, seconds)) {
			return false;
		}

		DATE4lab::SetDate(dd, mm, yy);

		this->hours = hours;
		this->minutes = minutes;
		this->seconds = seconds;

		return true;
	}

	void Print(char smb) const override {
		DATE4lab::Print(smb);

		std::cout
			<< " "
			<< std::setfill('0')
			<< std::setw(2) << hours
			<< ":"
			<< std::setw(2) << minutes
			<< ":"
			<< std::setw(2) << seconds;
	}
};

// 5lab
class DATE5lab {
private:
	unsigned dd;
	month mm;
	unsigned yy;
	char format;
public:
	void Print();
	void Print(char smb); /*3 Вывести дату по формат ДД* ММ* ГГ, где * -char smb +*/
	unsigned Valid(unsigned dd, month mm, unsigned yy); /*10 Проверка значений ДД.ММ.ГГ +*/
	DATE5lab() : dd(1), mm(jan), yy(1), format('.') {} /*12 Инициализация датой 01.01.0001 +*/
	unsigned SetDATE(unsigned dd, month mm, unsigned yy); /*13 Изменить дату +*/

	unsigned GetYear() {
		return (this->yy);
	}
	unsigned GetMonth() {
		return (this->mm);
	}
	unsigned GetDay() {
		return (this->dd);
	}

	bool operator== (const DATE5lab& other) const {
		return dd == other.dd &&
			mm == other.mm &&
			yy == other.yy;
	}

	bool operator<(const DATE5lab& other) const {
		if (yy != other.yy)
			return yy < other.yy;

		if (mm != other.mm)
			return mm < other.mm;

		return dd < other.dd;
	}
};

void DATE5lab::Print() {
	std::cout << std::setfill('0') << std::setw(2) << dd << format << std::setw(2) << static_cast<unsigned>(mm) << format << std::setw(4) << yy;
}

void DATE5lab::Print(char smb) {
	char sep = (smb == '\0') ? this->format : smb;
	std::cout << std::setfill('0') << std::setw(2) << dd << sep << std::setw(2) << static_cast<unsigned>(mm) << sep << std::setw(4) << yy;
}

unsigned DATE5lab::Valid(unsigned dd, month mm, unsigned yy) {
	if (dd > 31 || dd == 0) return 0;
	if (mm > 12) return 0;
	if (mm == feb) {
		if (yy % 400 == 0 || (yy % 4 == 0 && yy % 100 != 0))
		{
			if (dd > 29)
				return 0;
		}
		else {
			if (dd > 28)
				return 0;
		}
	}
	if (mm == apr || mm == jun || mm == sep || mm == nov) {
		if (dd > 30) return 0;
	}
	return 1;
}

unsigned DATE5lab::SetDATE(unsigned dd, month mm, unsigned yy) {
	if (DATE5lab::Valid(dd, mm, yy) == 1) {
		this->dd = dd;
		this->mm = mm;
		this->yy = yy;
		return 1;
	}
	else return 0;
}

// 6 lab

template <class T>

class Lab {
private:
	int N;
	std::vector<T> numbers;
public:

	Lab(int n) {
		N = n;
		numbers.resize(N);
	}

	void Input()
	{
		for (int i = 0; i < N; i++)
		{
			std::cout << "Add element [" << i << "]: ";
			std::cin >> numbers[i];
		}
	}

	void Print()
	{
		for (int i = 0; i < N; i++)
		{
			std::cout << numbers[i] << " ";
		}
		std::cout << std::endl;
	}

	// Если в последовательности N целых чисел есть хотя бы один член меньше 10,
	// то все отрицательные числа заменить их квадратами, в противном случае – домножить все члены на 2.

	void checkCondition() {
		bool condition = false;

		for (int i = 0; i < N; i++) {
			if (numbers[i] < 10) {
				condition = true;
				break;
			}
		}

		if (condition) {
			for (int i = 0; i < N; i++) {
				if (numbers[i] < 0) numbers[i] = numbers[i] * numbers[i];
			}
		}

		if (!condition) {
			for (int i = 0; i < N; i++) {
				numbers[i] = numbers[i] * 2;
			}
		}
	}
};


// 7lab

class DATE7lab {
private:
	unsigned dd;
	month mm;
	unsigned yy;
	char format;
public:
	//void Print(char smb); /*3 Вывести дату по формат ДД* ММ* ГГ, где * -char smb +*/
	unsigned Valid(unsigned dd, month mm, unsigned yy); /*10 Проверка значений ДД.ММ.ГГ +*/
	DATE7lab() : dd(1), mm(jan), yy(1), format('.') {} /*12 Инициализация датой 01.01.0001 +*/
	unsigned SetDATE(unsigned dd, month mm, unsigned yy); /*13 Изменить дату +*/

	unsigned GetYear() {
		return (this->yy);
	}
	unsigned GetMonth() {
		return (this->mm);
	}
	unsigned GetDay() {
		return (this->dd);
	}

	DATE7lab& operator>>(std::istream& in) {
		unsigned dd, mm, yy;

		in >> dd;

		if (in.peek() == '.' || in.peek() == '-' || in.peek() == '/') in.get();

		in >> mm;

		if (in.peek() == '.' || in.peek() == '-' || in.peek() == '/') in.get();

		in >> yy;

		if (in && Valid(dd, static_cast<month>(mm), yy)) {
			SetDATE(dd, static_cast<month>(mm), yy);
		}
		else {
			std::cout << "Error, date is not right\n";
		}

		return *this;
	}

	std::ostream& operator<<(std::ostream& out) {
		out << std::setfill('0')
			<< std::setw(2) << dd << '.'
			<< std::setw(2) << static_cast<unsigned>(mm) << '.'
			<< std::setw(4) << yy;

		return out;
	}

};


unsigned DATE7lab::Valid(unsigned dd, month mm, unsigned yy) {
	if (dd > 31 || dd == 0) return 0;
	if (mm > 12) return 0;
	if (mm == feb) {
		if (yy % 400 == 0 || (yy % 4 == 0 && yy % 100 != 0))
		{
			if (dd > 29)
				return 0;
		}
		else {
			if (dd > 28)
				return 0;
		}
	}
	if (mm == apr || mm == jun || mm == sep || mm == nov) {
		if (dd > 30) return 0;
	}
	return 1;
}

unsigned DATE7lab::SetDATE(unsigned dd, month mm, unsigned yy) {
	if (DATE7lab::Valid(dd, mm, yy) == 1) {
		this->dd = dd;
		this->mm = mm;
		this->yy = yy;
		return 1;
	}
	else return 0;
}

class conditionClass {
	private:
		float f;
		int i1, i2;
		char c2, c21;
	public:
		conditionClass() : f(0.1), i1(1), i2(1), c2('o'), c21('k') {};
		void setValues(int i2, int i1, char c2, char c21, float f) {
			this->i2 = i2;
			this->i1 = i1;
			this->c2 = c2;
			this->c21 = c21;
			this->f = f;
		}

		std::tuple<int, int, char, char, float> getValues() {
			return std::make_tuple(this->i2, this->i1, this->c2, this->c21, this->f);
		}
};