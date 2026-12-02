#include <iostream>
using namespace std;

class Payment
{
public:
    virtual void pay(double amount) = 0;
    virtual ~Payment() = default;
};

class CreditCardPayment : public Payment
{
public:
    void pay(double amount) override
    {
        cout << "Payment of Rs. " << amount
             << " using Credit Card\n";
    }
};

class UPIPayment : public Payment
{
public:
    void pay(double amount) override
    {
        cout << "Payment of Rs. " << amount
             << " using UPI\n";
    }
};

class PayPalPayment : public Payment
{
public:
    void pay(double amount) override
    {
        cout << "Payment of Rs. " << amount
             << " using PayPal\n";
    }
};

class PaymentCreator
{
public:
    virtual Payment* createPayment() = 0;
    virtual ~PaymentCreator() = default;
};

class UPIPaymentCreator : public PaymentCreator
{
public:
    Payment* createPayment() override
    {
        return new UPIPayment();
    }
};

class CreditCardCreator : public PaymentCreator
{
public:
    Payment* createPayment() override
    {
        return new CreditCardPayment();
    }
};

class PayPalCreator : public PaymentCreator
{
public:
    Payment* createPayment() override
    {
        return new PayPalPayment();
    }
};

int main()
{
    PaymentCreator* creator = new UPIPaymentCreator();
    Payment* payment = creator->createPayment();
    payment->pay(1000);

    delete payment;
    delete creator;

    return 0;
}