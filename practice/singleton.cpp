// #include <iostream>
// using namespace std;

// class Logger
// {
// public:
//     Logger()
//     {
//         cout << "Logger created\n";
//     }
//     void log(string message)
//     {
//         cout << message << endl;
//     }
// };

// int main()
// {
//     Logger l1;
//     Logger l2;

//     l1.log("First Log");
//     l2.log("Second log");
// }

// #include <iostream>
// using namespace std;

// class Logger
// {
// private:
//     Logger()
//     {
//         cout << "Logger created\n";
//     }

// public:
//     static Logger &getInstance()
//     {
//         static Logger instance;
//         return instance;
//     }
//     void log(string message)
//     {
//         cout << message << endl;
//     }
// };

// int main()
// {
//     Logger &l1 = Logger::getInstance();
//     Logger &l2 = Logger::getInstance();

//     l1.log("First Log");
//     l2.log("Second log");

//     cout << (&l1 == &l2) << endl;
// }

/*
3. How to explain both codes to an interviewer
First explain the normal version:
Initially, I have a Logger class with a public constructor,
so any client code can create multiple Logger objects.
For example, I can create l1 and l2, which are two independent instances.
If my requirement is to have only one shared Logger instance throughout the application,
this implementation doesn't satisfy that requirement.

Then explain the Singleton version:
To implement Singleton, I make the constructor private to prevent external object creation.
 Then I create a public static method called getInstance(),
 because I need to access the instance without creating an object first.
 Inside this method, I declare a static local instance,
 which is initialized only once.
 I return it by reference so that every caller accesses the same object.
 This ensures that the class provides a single instance through this access point.



 Singleton is a creational design pattern that ensures a class has only one instance and provides a global access point to that instance.
For example, if I have a Logger class and multiple parts of my application need to use it, I don't want each part to create a separate Logger object.
To implement Singleton in C++, first, I make the constructor private so that objects cannot be created directly from outside the class.
Then, I create a public static method called getInstance(), because I need a way to access the instance without creating an object first.
Inside this method, I declare a static local instance. This instance is created only once, and subsequent calls return the same instance.
I return it by reference so that callers access the same object without creating copies.
In modern C++, the initialization of this static local variable is thread-safe since C++11.
*/

#include <iostream>
using namespace std;

class Logger
{
private:
    Logger()
    {
        cout << "Logger Created\n";
    }

public:
    static Logger &getInstance()
    {
        static Logger instance;
        return instance;
    }
    void log(string message)
    {
        cout << message << endl;
    }

    int main()
    {
        Logger &l1 = Logger::getInstance();
        Logger &l2 = Logger::getInstance();

        l1.log("First Log");
        l2.log("Second Log");

        cout << (&l1 == &l2) << endl;
    }
};