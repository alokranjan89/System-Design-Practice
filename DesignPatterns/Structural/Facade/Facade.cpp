#include <iostream>
using namespace std;

// Subsystem 1
class TV {
public:
    void turnOn() {
        cout << "TV turned ON\n";
    }
};

// Subsystem 2
class SoundSystem {
public:
    void turnOn() {
        cout << "Sound System turned ON\n";
    }
};

// Subsystem 3
class DVDPlayer {
public:
    void play() {
        cout << "Movie Started\n";
    }
};

// Facade
class HomeTheaterFacade {
private:
    TV tv;
    SoundSystem sound;
    DVDPlayer dvd;

public:
    void watchMovie() {
        cout << "Preparing Home Theater...\n";

        tv.turnOn();
        sound.turnOn();
        dvd.play();
    }
};

// Client
int main() {

    HomeTheaterFacade homeTheater;

    homeTheater.watchMovie();

    return 0;
}