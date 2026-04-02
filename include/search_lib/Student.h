#ifndef LAB2_2_STUDENT_H
#define LAB2_2_STUDENT_H

#include <string>
#include <sstream>
#include <iomanip>

class Student {
private:
    std::string lastName;
    std::string firstName;
    std::string patronymic;
    std::string groupNumber;
    int birthYear;
    int birthMonth;
    int birthDay;

public:
    Student() : birthYear(0), birthMonth(0), birthDay(0) {}

    Student(const std::string& last, const std::string& first, const std::string& patron,
            const std::string& group, int year, int month, int day)
            : lastName(last), firstName(first), patronymic(patron),
              groupNumber(group), birthYear(year), birthMonth(month), birthDay(day) {}

    // Геттеры
    std::string GetLastName() const { return lastName; }
    std::string GetFirstName() const { return firstName; }
    std::string GetPatronymic() const { return patronymic; }
    std::string GetFullName() const { return lastName + " " + firstName + " " + patronymic; }
    std::string GetGroupNumber() const { return groupNumber; }
    int GetBirthYear() const { return birthYear; }
    int GetBirthMonth() const { return birthMonth; }
    int GetBirthDay() const { return birthDay; }

    std::string GetBirthDateString() const {
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << birthDay << "."
            << std::setw(2) << std::setfill('0') << birthMonth << "."
            << birthYear;
        return oss.str();
    }

    // Операторы сравнения для поиска по ФИО
    bool operator==(const Student& other) const {
        return GetFullName() == other.GetFullName();
    }

    bool operator!=(const Student& other) const {
        return !(*this == other);
    }

    bool operator<(const Student& other) const {
        return GetFullName() < other.GetFullName();
    }

    bool operator>(const Student& other) const {
        return GetFullName() > other.GetFullName();
    }

    // Вывод информации
    std::string ToString() const {
        std::ostringstream oss;
        oss << GetFullName() << " | Группа: " << groupNumber
            << " | Дата рождения: " << GetBirthDateString();
        return oss.str();
    }
};

#endif //LAB2_2_STUDENT_H
