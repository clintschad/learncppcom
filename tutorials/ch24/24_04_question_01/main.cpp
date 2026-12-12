#include <iostream>
#include <string>
using std::string;

class Fruit
{
private:
    string m_name;
    string m_color;

public:
    Fruit(string name, string color) :
    m_name{name}, m_color{color}
    {
    }

    const string& getName()  const { return m_name;  }
    const string& getColor() const { return m_color; }
};

class Apple : public Fruit
{
private:
    double m_fiber{};

public:
    Apple(string name, string color, double fiber) :
    Fruit{name, color}, m_fiber{fiber}
    {
    }

    double getFiber() const { return m_fiber; }
};

// Had to copy this part from the solution since I skipped Ch 21: Operator Overloading
std::ostream& operator<<(std::ostream& out, const Apple& a)
{
	out << "Apple(" << a.getName() << ", " << a.getColor() << ", " << a.getFiber() << ')';
	return out;
}

class Banana : public Fruit
{
public:
    Banana(string name, string color) :
    Fruit{name, color}
    {
    }
};

// Had to copy this part from the solution since I skipped Ch 21: Operator Overloading
std::ostream& operator<<(std::ostream& out, const Banana& b)
{
	out << "Banana(" << b.getName() << ", " << b.getColor() << ')';
	return out;
}

int main()
{
	const Apple a{ "Red delicious", "red", 4.2 };
	std::cout << a << '\n';

	const Banana b{ "Cavendish", "yellow" };
	std::cout << b << '\n';

	return 0;
}
