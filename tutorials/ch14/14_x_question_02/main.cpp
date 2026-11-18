#include <iostream>

class Fraction
{
private:
    int m_num{ 0 };
    int m_den{ 1 };

public:
    explicit Fraction(int numer=0, int denom=1)
        : m_num{numer}, m_den{denom}
    {}

    void setFraction()
    {
        std::cout << "Enter a value for numerator: ";
        std::cin >> m_num;
        std::cout << "Enter a value for denominator: ";
        std::cin >> m_den;
        std::cout << '\n';
    }

    Fraction multiply(const Fraction& f) const
    {
	Fraction temp{};
        temp.m_num = f.m_num * m_num;
        temp.m_den = f.m_den * m_den;

        return temp;
    }

    void printFraction(const Fraction& f) const
    {
        std::cout << f.m_num << '/' << f.m_den << '\n';
    }

};



int main()
{
    Fraction f1{};
    f1.setFraction();

    Fraction f2{};
    f2.setFraction();

    std::cout << "Your fractions multiplied together: ";

    f1.printFraction(f1.multiply(f2));
    // f1.multiply(true); // explicit for the constructor prevents this implicit conversion

    return 0;
}

