🚀 Real-Time Sensor Monitor in C++

Demonstrating real-time programming, threading, and problem-solving skills in C++

👋 Overview

This is a small, professional C++ program simulating a real-time sensor monitoring system.
It runs continuously, reads a simulated sensor, and ensures thread safety and precise timing.

Why this matters: This project shows that I can develop efficient, reliable, real-time software, a crucial skill for mission-critical applications.

⚡ Key Features

Simulates a sensor reading every 100ms

Detects out-of-range values and prints warnings

Prints execution deadline misses if processing is too slow

Implements thread safety using std::mutex

Uses modern C++17 features

🛠 Skills Demonstrated

Real-time programming & precise timing (std::chrono)

Multithreading and synchronization (std::thread, std::mutex)

Randomized simulations (<random>)

Problem-solving and debugging

Clean, readable, professional C++ code

💻 How to Run

Clone the repo:

git clone https://github.com/YOUR_USERNAME/RealTimeSensorMonitor.git
cd RealTimeSensorMonitor


Build using Visual Studio Code or your preferred IDE:

g++ -std=c++17 -pthread main.cpp -o sensor_monitor
./sensor_monitor


The -pthread flag is needed for multithreading.

📖 Example Output
[INFO] Sensor value: 45
[WARNING] Sensor value: 110
[INFO] Sensor value: 78
[ERROR] Deadline missed!


[INFO] → Normal value

[WARNING] → Sensor out of range

[ERROR] → Missed real-time deadline