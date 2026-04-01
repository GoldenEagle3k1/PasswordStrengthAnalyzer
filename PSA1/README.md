# Advanced Password Strength Analyzer

A C++ console application that evaluates the security of passwords, calculates entropy, estimates brute-force cracking time, and generates secure passwords.

## Features
*   **Real-time Analysis:** Validates length, case, numbers, and special characters.
*   **Secure Input:** Hides password input from the screen using asterisk masking.
*   **Entropy & Time-to-Crack:** Calculates the mathematical complexity (bits) and estimates how long it would take to brute-force offline.
*   **Color-coded UI:** Provides immediate visual feedback (Weak/Medium/Strong).
*   **Password Generator:** Optionally generates a highly secure, random password if the input is weak.

## Technologies Used
*   C++14
*   Windows API (Console Colors)