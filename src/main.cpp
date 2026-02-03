#include <iostream>     // Provides std::cout for console output
#include <thread>       // Provides std::thread, std::this_thread::sleep_until
#include <chrono>       // Provides precise time measurements
#include <mutex>        // Provides std::mutex for thread safety
#include <random>       // Provides random number generation

// Mutex to protect access to sensor (thread safety)
std::mutex sensorMutex;

/*
  Function: readSensor
  Purpose: Simulates reading a sensor by returning a random integer between 0 and 120.
*/
int readSensor()
{
    static std::default_random_engine engine;              // Random engine, static to keep state
    static std::uniform_int_distribution<int> dist(0,120); // Distribution from 0 to 120
    return dist(engine);                                  // Generate and return random value
}

int main()
{
    const int PERIOD_MS = 100;  // Each cycle runs every 100 milliseconds (real-time period)
    auto nextCycle = std::chrono::steady_clock::now(); // Current time as starting point

    while (true)  // Infinite loop simulating continuous real-time monitoring
    {
        nextCycle += std::chrono::milliseconds(PERIOD_MS); // Set next cycle time

        auto startTime = std::chrono::steady_clock::now(); // Record start time of this loop
        int sensorValue; // Variable to store sensor value

        // Thread-safe access to sensor
        {
            std::lock_guard<std::mutex> lock(sensorMutex); // Lock mutex for exclusive access
            sensorValue = readSensor();                    // Read sensor value
        } // Mutex automatically released here

        // Check if sensor value is outside safe range
        if (sensorValue < 20 || sensorValue > 100)
            std::cout << "[WARNING] Sensor value: " << sensorValue << "\n";
        else
            std::cout << "[INFO] Sensor value: " << sensorValue << "\n";

        auto endTime = std::chrono::steady_clock::now(); // Record end time of this loop
        auto executionTime = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime); // Calculate loop duration

        // Check if loop exceeded the real-time period
        if (executionTime.count() > PERIOD_MS)
            std::cout << "[ERROR] Deadline missed!\n";

        // Sleep until the next cycle to maintain real-time timing
        std::this_thread::sleep_until(nextCycle);
    }

    return 0; // Program will never reach here due to infinite loop
}
