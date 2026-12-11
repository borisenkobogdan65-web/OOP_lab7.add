
#include <iostream>
#include <stdexcept>
#include <exception>
using namespace std;

// 1. Власне виключення — порожній клас
class EmptyException {};

// 2. Власне виключення — незалежний клас з полями
class DetailedException
{
public:
    int hours;
    int minutes;

    DetailedException(int h, int m)
        : hours(h), minutes(m) {
    }
};

// 3. Власне виключення — спадкоємець std::exception
class TimeException : public exception
{
public:
    int hours;
    int minutes;

    TimeException(int h, int m)
        : hours(h), minutes(m) {
    }

    const char* what() const noexcept override
    {
        return "Incorrect time parameters!";
    }
};

// Перевірка параметрів
void checkTime(int h, int m)
{
    if (h < 0 || m < 0 || m >= 60)
        throw invalid_argument("Invalid hours or minutes!");
}

// Варіант 1: без специфікації виключень
long long convert1(int h, int m)
{
    checkTime(h, m);
    return h * 3600LL + m * 60LL;
}

// Варіант 2: порожня специфікація throw()
long long convert2(int h, int m) throw()
{
    try
    {
        if (h < 0 || m < 0 || m >= 60)
            throw EmptyException{};

        return h * 3600LL + m * 60LL;
    }
    catch (EmptyException&)
    {
        cout << "Empty exception handled inside function!" << endl;
        return -1;
    }
}

// Варіант 3: стандартне виключення
long long convert3(int h, int m) noexcept(false)
{
    if (h < 0 || m < 0 || m >= 60)
        throw invalid_argument("Standard exception!");

    return h * 3600LL + m * 60LL;
}

// Варіант 4: власні виключення
long long convert4(int h, int m) noexcept(false)
{
    if (h < 0)
        throw EmptyException{};

    if (m < 0)
        throw DetailedException(h, m);

    if (m >= 60)
        throw TimeException(h, m);

    return h * 3600LL + m * 60LL;
}

int main()
{
    setlocale(LC_ALL, "Ukrainian");

    int h, m;

    cout << "LABORATORY WORK 7" << endl;
    cout << "Conversion of hours and minutes into seconds"
        << endl << endl;

    cout << "Enter hours: ";
    cin >> h;

    cout << "Enter minutes: ";
    cin >> m;

    cout << endl;

    // Варіант 1
    try
    {
        cout << "Variant 1: "
            << convert1(h, m) << " seconds" << endl;
    }
    catch (const exception& e)
    {
        cout << "Variant 1 error: " << e.what() << endl;
    }

    // Варіант 2
    cout << "Variant 2: "
        << convert2(h, m) << " seconds" << endl;

    // Варіант 3
    try
    {
        cout << "Variant 3: "
            << convert3(h, m) << " seconds" << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << "Variant 3 error: " << e.what() << endl;
    }

    // Варіант 4
    try
    {
        cout << "Variant 4: "
            << convert4(h, m) << " seconds" << endl;
    }
    catch (EmptyException&)
    {
        cout << "Empty custom exception caught!" << endl;
    }
    catch (DetailedException& e)
    {
        cout << "Detailed exception caught! "
            << "Hours: " << e.hours
            << ", minutes: " << e.minutes << endl;
    }
    catch (const TimeException& e)
    {
        cout << e.what() << endl;
        cout << "Hours: " << e.hours
            << ", minutes: " << e.minutes << endl;
    }

    return 0;
}
