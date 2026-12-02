// #include <iostream>
// using namespace std;

// class EmailNotification
// {
// public:
//     void send()
//     {
//         cout << "Sending Email\n";
//     }
// };

// class SMSNotification
// {
// public:
//     void send()
//     {
//         cout << "Sending SMS\n";
//     }
// };

// int main()
// {
//     EmailNotification email;
//     email.send();

//     SMSNotification sms;
//     sms.send();
// }

#include <iostream>
using namespace std;

class Notification
{
public:
    virtual void send() = 0;
    virtual ~Notification() {};
};

class SMSNotification : public Notification
{
public:
    void send() override
    {
        cout << "Sending SMS\n";
    }
};

class EmailNotification : public Notification
{
public:
    void send() override
    {
        cout << "Sending Email\n";
    }
};

class NotificationCreator
{
public:
    // The base creator doesn't decide which notification to create.
    //  It leaves that decision to its concrete creator subclasses.
    virtual Notification *createNotification() = 0;
    virtual ~NotificationCreator() {};
};

class EmailCreator : public NotificationCreator
{
public:
    Notification *createNotification() override
    {
        return new EmailNotification;
    }
};

class SMSCreator : public NotificationCreator
{
public:
    Notification *createNotification() override
    {
        return new SMSNotification();
    }
};

int main()
{
    NotificationCreator *creator = new EmailCreator();
    Notification *notification = creator->createNotification();
    notification->send();

    delete notification;
    delete creator;
}
