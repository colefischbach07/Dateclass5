
#include "Date.h"

const int Date::daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };



Date::Date(int m, int d, int y)
{
    if (isValid(m, d, y))
    {
        month = m; day = d; year = y;
    }
    else {
        month = 1; day = 1; year = 2000; // Default fallback
    }
}



// Prefix Increment
Date& Date::operator++()
{
    helpIncrement();
    return *this;
}

// Postfix Increment
Date Date::operator++(int)
{
    Date temp = *this;
    helpIncrement();
    return temp;
}



// Prefix Decrement
Date& Date::operator--()
{
    helpDecrement();
    return *this;
}

// Postfix Decrement
Date Date::operator--(int)
{
    Date temp = *this;
    helpDecrement();
    return temp;
}


// Subtraction: How many days apart?
int Date::operator-(const Date& other) const
{
    int count = 0;
    Date d1 = *this;
    Date d2 = other;


    if (d1.year < d2.year || (d1.year == d2.year && d1.month < d2.month) ||
        (d1.year == d2.year && d1.month == d2.month && d1.day < d2.day))
    {
        while (d1.day != d2.day || d1.month != d2.month || d1.year != d2.year)
        {
            d1.helpIncrement();
            count++;
        }
    }
    else {
        while (d1.day != d2.day || d1.month != d2.month || d1.year != d2.year)
        {
            d2.helpIncrement();
            count++;
        }
    }
    return count;
}

void Date::helpIncrement()
{
    int maxDays = daysInMonth[month];
    if (month == 2 && isLeapYear(year)) maxDays = 29;

    if (day < maxDays)
    {
        day++;
    }
    else
    {

        day = 1;
        if (month < 12)
        {
            month++;
        }
        else
        {
            month = 1;
            year++;
        }
    }
}


void Date::helpDecrement()
{
    if (day > 1)
    {
        day--;
    }
    else
    {
        if (month > 1)
        {
            month--;
        }
        else
        {
            month = 12;
            year--;
        }
        day = daysInMonth[month];
        if (month == 2 && isLeapYear(year)) day = 29;
    }
}

bool Date::isLeapYear(int y) const
{
    return (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0));
}


// Output: April 18, 2014
std::ostream& operator<<(std::ostream& out, const Date& d)
{

    static std::string names[] = { "", "January", "February", "March", "April", "May", "June",
                                    "July", "August", "September", "October", "November", "December" };
    out << names[d.month] << " " << d.day << ", " << d.year;
    return out;
}

// Input: Prompts and validates
std::istream& operator>>(std::istream& in, Date& d)
{
    int m, dayVal, y;
    std::cout << "Enter Month Day Year (separated by spaces): ";
    in >> m >> dayVal >> y;

    // Check if the input is actually valid before assigning
    if (d.isValid(m, dayVal, y))
    {
        d.month = m; d.day = dayVal; d.year = y;
    }
    else
    {
        std::cout << "Invalid date input. Keeping previous date." << std::endl;
    }
    return in;
}


bool Date::isValid(int m, int d, int y) const
{
    if (m < 1 || m > 12 || y < 1) return false;
    int maxDays = daysInMonth[m];
    if (m == 2 && isLeapYear(y)) maxDays = 29;
    return (d >= 1 && d <= maxDays);
}

