#include "Date.h"
#include <stdbool.h>
#include <iostream>
using std::cout;
using std::cin;
using std::ostream;
using std::istream;

ostream& operator<<(ostream& out, const Date& d)
{
	out << d._year << d._month << d._day;
	return out;
}

istream& operator>>(istream& in, Date& d)
{
	in >> d._year >> d._month >> d._day;
	return in;
}

int main()
{
	Date d1;
	cout << d1;
	cout << 1;
	std::cout << 1;
	return 0;
}

int Date::GetMonthDay(int year, int month)
{
	int day_of_month[12] =
	{ 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if(month == 2 
		&& ((year % 4 == 0 && year % 100 != 0) ||
			(year % 400 == 0)))
	{
		day_of_month[month - 1] = 29;
	}
	return day_of_month[month - 1];
}

Date::Date(int year, int month, int day)
{
	_year  = year;
	_month = month;
	_day   = day;
}

Date::Date(const Date& d)
{
	_year  = d._year;
	_month = d._month;
	_day   = d._day;
}

Date& Date::operator=(const Date& d)
{
	_year  = d._year;
	_month = d._month;
	_day   = d._day;

	return (*this);
}

Date::~Date()
{
	_year  = 0;
	_month = 0;
	_day   = 0;
}

Date& Date::operator+=(int day)
{
	_day += day;
	while (_day > GetMonthDay(_year, _month))
	{
		_day -= GetMonthDay(_year, _month);
		_month++;
		if (_month > 12)
		{
			_year++;
			_month -= 12;
		}
	}
	return *this;
}

Date Date::operator+(int day)
{
	Date tmp(*this);
	tmp._day += day;
	while (tmp._day > GetMonthDay(tmp._year, tmp._month))
	{
		tmp._day -= GetMonthDay(tmp._year, tmp._month);
		tmp._month++;
		if (tmp._month > 12)
		{
			tmp._year++;
			tmp._month -= 12;
		}
	}
	return tmp;
}

Date Date::operator-(int day)
{
	Date tmp(*this);
	tmp._day -= day;
	while (tmp._day <= 0)
	{
		tmp._month--;
		if (tmp._month == 0)
		{
			tmp._year--;
			tmp._month = 12;
		}
		tmp._day += GetMonthDay(tmp._year, tmp._month);
	}
	return tmp;
}

Date& Date::operator-=(int day)
{
	_day -= day;
	while (_day <= 0)
	{
		_month--;
		if (_month == 0)
		{
			_year--;
			_month = 12;
		}
		_day += GetMonthDay(_year, _month);
	}
	return *this;
}

Date& Date::operator++()
{
	*this = *this + 1;
	return *this;
}

Date Date::operator++(int)
{
	Date tmp = *this;
	*this = *this + 1;
	return tmp;
}

Date Date::operator--(int)
{
	Date tmp = *this;
	*this = *this - 1;
	return tmp;
}

Date& Date::operator--()
{
	*this = *this - 1;
	return *this;
}

bool Date::operator>(const Date& d)
{
	if (_year > d._year)
	{
		return true;
	}
	else if (_year == d._year && _month > d._month)
	{
		return true;
	}
	else if (_year == d._year && _month == d._month && _day > d._day)
	{
		return true;
	}
	return false;
}

bool Date::operator==(const Date& d)
{
	return _year == d._year && _month == d._month && _day == d._day;
}

bool Date::operator >= (const Date& d)
{
	if (*this > d || *this == d)
		return true;
	return false;
}

bool Date::operator < (const Date& d)
{
	if (!(*this >= d))
		return true;
	return false;
}

bool Date::operator <= (const Date& d)
{
	if (!(*this > d))
		return true;
	return false;
}

bool Date::operator != (const Date& d)
{
	if (*this == d)
		return false;
	return true;
}

int Date::operator-(const Date& d)
{
	Date max = *this;
	Date min = d;
	if (max < d)
	{
		max = d;
		min = *this;
	}
	int days = 0;
	while (min < max)
	{
		min++;
		days++;
	}
	return days;
}


