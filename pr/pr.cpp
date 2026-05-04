#include "String.h"
#include <iostream>
using  namespace std;

int main()
{
    String s1("Program");
    String s2("String");

    cout << "Concat: ";
    cout << s1.concat(" String") << endl;

    cout << "Intersect: ";
    cout << s1.intersect("language") << endl;

    cout << "Compare: " << String::compare(s1, s2) << endl;

    cout << "Counter: " << String::getCounter() << endl;
}