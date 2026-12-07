#include <iostream>
#include <string>
#include <string_view>
#include "random.h"

using std::string;
using std::string_view;
using std::cout;

class Monster
{
public:
    enum Type
    {
        dragon,
        goblin,
        ogre,
        orc,
        skeleton,
        troll,
        vampire,
        zombie,
        maxMonsterTypes,
    };

private:
    Type m_type{};
    string m_name{"???"};
    string m_roar{"???"};
    int m_hitPoints{};

public:
    Monster(Type type, string_view name, string_view roar, int hitPoints)
    : m_type{type}, m_name{name}, m_roar{roar}, m_hitPoints{hitPoints}
    {
    }

    constexpr string_view getTypeString(Type type) const
    {
        switch(type)
        {
        case dragon: return "dragon"; break;
        case goblin: return "goblin"; break;
        case ogre: return "ogre"; break;
        case orc: return "orc"; break;
        case skeleton: return "skeleton"; break;
        case troll: return "troll"; break;
        case vampire: return "vampire"; break;
        case zombie: return "zombie"; break;
        default: return "???"; break;
        }
    }

    void print() const
    {
        if (m_hitPoints <= 0)
        {
            cout << m_name << " the " << getTypeString(m_type) << " is dead.\n";
        }
        else
        {
            cout << m_name << " the " << getTypeString(m_type) << " has ";
            cout << m_hitPoints << " hit points and says " << m_roar << ".\n";
        }
    }
};

namespace MonsterGenerator
{
    string_view getName(int idx)
    {
        switch(idx)
        {
        case 0: return "Blarg";
        case 1: return "Bones";
        case 2: return "Pksh";
        case 3: return "Tyrn";
        case 4: return "Creeper";
        case 5: return "Hans";
        default: return "???";
        }
    }

    string_view getRoar(int idx)
    {
        switch(idx)
        {
        case 0: return "*ROAR*";
        case 1: return "*rattle*";
        case 2: return "*hiss*";
        case 3: return "*whine*";
        case 4: return "*growl*";
        case 5: return "*burp*";
        default: return "???";
        }
    }

    Monster generate()
    {
        return Monster
        {
            static_cast<Monster::Type>(Random::get(0, Monster::maxMonsterTypes-1)),
            getName(Random::get(0, 5)),
            getRoar(Random::get(0, 5)), 
            Random::get(1, 100)
        };
    }
};


int main()
{
    // Monster skeleton{ Monster::skeleton, "Bones", "*rattle*", 4 };
	// skeleton.print();

	// Monster vampire{ Monster::vampire, "Nibblez", "*hiss*", 0 };
	// vampire.print();

    // Monster m{ MonsterGenerator::generate() };
	// m.print();

    Monster m{ MonsterGenerator::generate() };
	m.print();

    return 0;
}
