
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <mutex>
#include <ctime>
#include <cmath>
#include <atomic>

using namespace std;

// ==========================================
// 1. VEHICLE
// ==========================================

enum class VehicleType
{
    BIKE,
    CAR,
    TRUCK
};

class Vehicle
{
private:
    string licensePlate;
    VehicleType type;

public:
    Vehicle(string licensePlate, VehicleType type)
    {
        this->licensePlate = licensePlate;
        this->type = type;
    }

    string getLicensePlate() const
    {
        return licensePlate;
    }

    VehicleType getType() const
    {
        return type;
    }
};

// ==========================================
// 2. PARKING SPOT
// ==========================================

class ParkingSpot
{
private:
    int spotId;
    VehicleType supportedType;
    Vehicle* parkedVehicle;

    friend class ParkingLot;

public:
    ParkingSpot(int spotId, VehicleType supportedType)
    {
        this->spotId = spotId;
        this->supportedType = supportedType;
        this->parkedVehicle = nullptr;
    }

    bool isAvailable() const
    {
        return parkedVehicle == nullptr;
    }

    bool canFitVehicle(Vehicle* vehicle) const
    {
        return vehicle != nullptr &&
               isAvailable() &&
               vehicle->getType() == supportedType;
    }

    int getSpotId() const
    {
        return spotId;
    }
};

// ==========================================
// 3. PARKING FLOOR
// ==========================================

class ParkingFloor
{
private:
    int floorNumber;
    vector<unique_ptr<ParkingSpot>> spots;

public:
    ParkingFloor(int floorNumber)
    {
        this->floorNumber = floorNumber;
    }

    void addParkingSpot(int spotId, VehicleType type)
    {
        spots.push_back(
            make_unique<ParkingSpot>(spotId, type)
        );
    }

    int getFloorNumber() const
    {
        return floorNumber;
    }

    ParkingSpot* findAvailableSpot(Vehicle* vehicle)
    {
        for (auto& spot : spots)
        {
            if (spot->canFitVehicle(vehicle))
            {
                return spot.get();
            }
        }

        return nullptr;
    }
};

// ==========================================
// 4. PARKING LOT
// ==========================================

class ParkingLot
{
private:
    vector<unique_ptr<ParkingFloor>> floors;
    mutex mtx;

public:
    void addFloor(int floorNumber)
    {
        floors.push_back(
            make_unique<ParkingFloor>(floorNumber)
        );
    }

    ParkingFloor* getFloor(int floorNumber)
    {
        for (auto& floor : floors)
        {
            if (floor->getFloorNumber() == floorNumber)
            {
                return floor.get();
            }
        }

        return nullptr;
    }

    // Thread-safe vehicle allocation
    ParkingSpot* parkVehicle(Vehicle* vehicle)
    {
        if (vehicle == nullptr)
        {
            return nullptr;
        }

        lock_guard<mutex> lock(mtx);

        for (auto& floor : floors)
        {
            ParkingSpot* spot =
                floor->findAvailableSpot(vehicle);

            if (spot != nullptr)
            {
                spot->parkedVehicle = vehicle;

                cout << "Vehicle Parked Successfully!"
                     << endl;

                return spot;
            }
        }

        cout << "No Parking Spot Available!" << endl;

        return nullptr;
    }

    // Thread-safe spot release
    bool releaseSpot(ParkingSpot* spot)
    {
        if (spot == nullptr)
        {
            return false;
        }

        lock_guard<mutex> lock(mtx);

        if (spot->parkedVehicle == nullptr)
        {
            return false;
        }

        spot->parkedVehicle = nullptr;

        return true;
    }
};

// ==========================================
// 5. PARKING TICKET
// ==========================================

enum class TicketStatus
{
    ACTIVE,
    PROCESSING,
    PAID
};

class ParkingTicket
{
private:
    int ticketId;
    Vehicle* vehicle;
    ParkingSpot* spot;

    time_t entryTime;
    time_t exitTime;

    TicketStatus status;
    mutex ticketMutex;

public:
    ParkingTicket(
        int ticketId,
        Vehicle* vehicle,
        ParkingSpot* spot
    )
    {
        this->ticketId = ticketId;
        this->vehicle = vehicle;
        this->spot = spot;

        entryTime = time(nullptr);
        exitTime = 0;

        status = TicketStatus::ACTIVE;
    }

    int getTicketId() const
    {
        return ticketId;
    }

    time_t getEntryTime() const
    {
        return entryTime;
    }

    time_t getExitTime()
    {
        lock_guard<mutex> lock(ticketMutex);
        return exitTime;
    }

    Vehicle* getVehicle() const
    {
        return vehicle;
    }

    ParkingSpot* getSpot() const
    {
        return spot;
    }

    // Prevent duplicate exit processing
    bool startExit()
    {
        lock_guard<mutex> lock(ticketMutex);

        if (status != TicketStatus::ACTIVE)
        {
            return false;
        }

        status = TicketStatus::PROCESSING;

        // Keep the first exit time for payment retries
        if (exitTime == 0)
        {
            exitTime = time(nullptr);
        }

        return true;
    }

    void completeExit(bool success)
    {
        lock_guard<mutex> lock(ticketMutex);

        if (success)
        {
            status = TicketStatus::PAID;
        }
        else
        {
            status = TicketStatus::ACTIVE;
        }
    }
};

// ==========================================
// 6. ENTRY GATE
// ==========================================

class EntryGate
{
private:
    int gateId;
    ParkingLot* parkingLot;

    static atomic<int> nextTicketId;

public:
    EntryGate(int gateId, ParkingLot* parkingLot)
    {
        this->gateId = gateId;
        this->parkingLot = parkingLot;
    }

    unique_ptr<ParkingTicket> enter(Vehicle* vehicle)
    {
        if (vehicle == nullptr || parkingLot == nullptr)
        {
            return nullptr;
        }

        ParkingSpot* spot =
            parkingLot->parkVehicle(vehicle);

        if (spot == nullptr)
        {
            return nullptr;
        }

        int id = nextTicketId.fetch_add(1);

        return make_unique<ParkingTicket>(
            id,
            vehicle,
            spot
        );
    }
};

atomic<int> EntryGate::nextTicketId{1};

// ==========================================
// 7. PRICING STRATEGY
// ==========================================

class PricingStrategy
{
public:
    virtual double calculatePrice(
        time_t entryTime,
        time_t exitTime
    ) = 0;

    virtual ~PricingStrategy() = default;
};

// ==========================================
// 8. HOURLY PRICING
// ==========================================

class HourlyPricing : public PricingStrategy
{
public:
    double calculatePrice(
        time_t entryTime,
        time_t exitTime
    ) override
    {
        double seconds =
            difftime(exitTime, entryTime);

        if (seconds <= 0)
        {
            return 20;
        }

        double hours = ceil(seconds / 3600.0);

        return hours * 20;
    }
};

// ==========================================
// 9. WEEKEND PRICING
// ==========================================

class WeekendPricing : public PricingStrategy
{
public:
    double calculatePrice(
        time_t entryTime,
        time_t exitTime
    ) override
    {
        double seconds =
            difftime(exitTime, entryTime);

        if (seconds <= 0)
        {
            return 30;
        }

        double hours = ceil(seconds / 3600.0);

        return hours * 30;
    }
};

// ==========================================
// 10. EVENT PRICING
// ==========================================

class EventPricing : public PricingStrategy
{
public:
    double calculatePrice(
        time_t entryTime,
        time_t exitTime
    ) override
    {
        double seconds =
            difftime(exitTime, entryTime);

        if (seconds <= 0)
        {
            return 50;
        }

        double hours = ceil(seconds / 3600.0);

        return hours * 50;
    }
};

// ==========================================
// 11. PAYMENT STRATEGY
// ==========================================

class PaymentStrategy
{
public:
    virtual bool pay(double amount) = 0;

    virtual ~PaymentStrategy() = default;
};

// ==========================================
// 12. UPI PAYMENT
// ==========================================

class UPIPayment : public PaymentStrategy
{
public:
    bool pay(double amount) override
    {
        cout << "Paid Rs. " << amount
             << " using UPI" << endl;

        return true;
    }
};

// ==========================================
// 13. CARD PAYMENT
// ==========================================

class CardPayment : public PaymentStrategy
{
public:
    bool pay(double amount) override
    {
        cout << "Paid Rs. " << amount
             << " using Card" << endl;

        return true;
    }
};

// ==========================================
// 14. CASH PAYMENT
// ==========================================

class CashPayment : public PaymentStrategy
{
public:
    bool pay(double amount) override
    {
        cout << "Paid Rs. " << amount
             << " using Cash" << endl;

        return true;
    }
};

// ==========================================
// 15. PAYMENT PROCESSOR
// ==========================================

class PaymentProcessor
{
public:
    bool processPayment(
        PaymentStrategy* strategy,
        double amount
    )
    {
        if (strategy == nullptr)
        {
            return false;
        }

        return strategy->pay(amount);
    }
};

// ==========================================
// 16. EXIT GATE
// ==========================================

class ExitGate
{
private:
    int gateId;
    ParkingLot* parkingLot;

    PricingStrategy* pricingStrategy;
    PaymentProcessor paymentProcessor;

public:
    ExitGate(
        int gateId,
        ParkingLot* parkingLot,
        PricingStrategy* pricingStrategy
    )
    {
        this->gateId = gateId;
        this->parkingLot = parkingLot;
        this->pricingStrategy = pricingStrategy;
    }

    bool processExit(
        ParkingTicket* ticket,
        PaymentStrategy* payment
    )
    {
        if (
            ticket == nullptr ||
            payment == nullptr ||
            parkingLot == nullptr ||
            pricingStrategy == nullptr
        )
        {
            return false;
        }

        // Step 1: Lock ticket for exit processing
        if (!ticket->startExit())
        {
            cout << "Ticket already processed!"
                 << endl;

            return false;
        }

        // Step 2: Calculate price
        double amount = pricingStrategy->calculatePrice(
            ticket->getEntryTime(),
            ticket->getExitTime()
        );

        cout << "Parking Fee: Rs. "
             << amount << endl;

        // Step 3: Process payment
        bool paymentSuccessful =
            paymentProcessor.processPayment(
                payment,
                amount
            );

        if (!paymentSuccessful)
        {
            ticket->completeExit(false);

            cout << "Payment Failed!" << endl;

            return false;
        }

        // Step 4: Release parking spot
        bool released =
            parkingLot->releaseSpot(ticket->getSpot());

        if (!released)
        {
            ticket->completeExit(false);

            cout << "Could not release parking spot!"
                 << endl;

            return false;
        }

        // Step 5: Mark ticket as paid
        ticket->completeExit(true);

        cout << "Vehicle Exited Successfully!"
             << endl;

        return true;
    }
};

// ==========================================
// 17. MAIN FUNCTION
// ==========================================

int main()
{
    // Create parking lot
    ParkingLot parkingLot;

    // Create floors
    parkingLot.addFloor(1);
    parkingLot.addFloor(2);

    // Configure floor 1
    ParkingFloor* floor1 = parkingLot.getFloor(1);

    floor1->addParkingSpot(101, VehicleType::CAR);
    floor1->addParkingSpot(102, VehicleType::BIKE);
    floor1->addParkingSpot(103, VehicleType::TRUCK);

    // Configure floor 2
    ParkingFloor* floor2 = parkingLot.getFloor(2);

    floor2->addParkingSpot(201, VehicleType::CAR);
    floor2->addParkingSpot(202, VehicleType::BIKE);

    // Create vehicles
    Vehicle car(
        "BR01AB1234",
        VehicleType::CAR
    );

    Vehicle bike(
        "BR01CD5678",
        VehicleType::BIKE
    );

    // Create multiple entry gates
    EntryGate entryGate1(1, &parkingLot);
    EntryGate entryGate2(2, &parkingLot);

    // Vehicle enters
    unique_ptr<ParkingTicket> carTicket =
        entryGate1.enter(&car);

    unique_ptr<ParkingTicket> bikeTicket =
        entryGate2.enter(&bike);

    // Check tickets
    if (carTicket == nullptr || bikeTicket == nullptr)
    {
        cout << "Parking entry failed!" << endl;
        return 0;
    }

    cout << "\nCar Ticket ID: "
         << carTicket->getTicketId() << endl;

    cout << "Bike Ticket ID: "
         << bikeTicket->getTicketId() << endl;

    // Create pricing strategies
    HourlyPricing hourlyPricing;

    // Create payment methods
    UPIPayment upi;
    CardPayment card;

    // Create multiple exit gates
    ExitGate exitGate1(
        1,
        &parkingLot,
        &hourlyPricing
    );

    ExitGate exitGate2(
        2,
        &parkingLot,
        &hourlyPricing
    );

    // Car exits using UPI
    cout << "\n--- Car Exit ---" << endl;

    exitGate1.processExit(
        carTicket.get(),
        &upi
    );

    // Bike exits using Card
    cout << "\n--- Bike Exit ---" << endl;

    exitGate2.processExit(
        bikeTicket.get(),
        &card
    );

    return 0;
}
