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


