#include <iostream>
#include "Date.h"

int main()
{
    // 1. Creation & Output
    Date d1(4, 18, 2014);
    Date d2(4, 10, 2014);
    std::cout << "Date 1: " << d1 << "\nDate 2: " << d2 << std::endl;

    // 2. Subtraction
    std::cout << "Days between: " << (d1 - d2) << " (Expected: 8)" << std::endl;

    // 3. Year Boundary & Increment
    Date endOfYear(12, 31, 2024);
    std::cout << "\nNew Year's Eve: " << endOfYear;
    std::cout << "\nAfter Prefix ++: " << ++endOfYear << " (Expected: Jan 1, 2025)";

    // 4. Leap Year  Test
    Date leap(2, 28, 2008);
    std::cout << "\n\nLeap Year Feb 28: " << leap;
    leap++;
    std::cout << "\nAfter Postfix ++: " << leap << " (Expected: Feb 29, 2008)";
    leap++;
    std::cout << "\nAfter another ++: " << leap << " (Expected: Mar 1, 2008)";

    // 5.  Input Test
    Date custom;
    std::cin >> custom;
    std::cout << "You entered: " << custom << std::endl;

    return 0;
}


/////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>

class Date
{
    //Stream operators 
    friend std::ostream& operator<<(std::ostream& out, const Date& d);
    friend std::istream& operator>>(std::istream& in, Date& d);

public:
    Date(int m = 1, int d = 1, int y = 2000);

    // Unary Operators
    Date& operator++();       // Prefix (++d)
    Date operator++(int);     // Postfix (d++)
    Date& operator--();       // Prefix (--d)
    Date operator--(int);     // Postfix (d--)

    // Subtraction ( returns difference in days )
    int operator-(const Date& other) const;

    // Helper for validation
    bool isValid(int m, int d, int y) const;

private:
    int month, day, year;
    static const int daysInMonth[];
    void helpIncrement();
    void helpDecrement();
    bool isLeapYear(int y) const;
};

#endif
