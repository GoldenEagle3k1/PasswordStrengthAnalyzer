#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <conio.h>    // For _getch()
#include <windows.h>  // For console colors
#include <cmath>      // For pow() and log2()
#include <random>     // For password generation

using namespace std;

// Helper function to set console text color
void setConsoleColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

// Function to safely read password and mask it with asterisks
string getHiddenPassword() {
    string password = "";
    char ch;
    while (true) {
        ch = _getch(); // Read a character without printing it
        if (ch == '\r') { // Enter key
            cout << endl;
            break;
        }
        else if (ch == '\b') { // Backspace key
            if (password.length() > 0) {
                password.pop_back();
                cout << "\b \b"; // Erase asterisk from screen
            }
        }
        else {
            password += ch;
            cout << '*'; // Print asterisk instead of the character
        }
    }
    return password;
}

// Check for common weak passwords
bool isCommonPassword(const string& password) {
    vector<string> commonPasswords = { "password", "123456", "12345678", "admin", "qwerty", "iloveyou" };
    for (const string& common : commonPasswords) {
        if (password == common) {
            return true;
        }
    }
    return false;
}

// Translate entropy bits to human readable cracking time (assuming 100 Billion guesses/sec)
string estimateTimeToCrack(double entropy) {
    double combinations = pow(2, entropy);
    double guessesPerSecond = 100e9; // 100 Billion/sec offline attack
    double seconds = combinations / guessesPerSecond;

    if (seconds < 1) return "Instantly";
    if (seconds < 60) return to_string((int)seconds) + " seconds";
    if (seconds < 3600) return to_string((int)(seconds / 60)) + " minutes";
    if (seconds < 86400) return to_string((int)(seconds / 3600)) + " hours";
    if (seconds < 31536000) return to_string((int)(seconds / 86400)) + " days";
    if (seconds < 3153600000) return to_string((int)(seconds / 31536000)) + " years";
    return "Centuries (Highly Secure)";
}

// Generates a highly secure password
string generateStrongPassword(int length = 16) {
    const string lower = "abcdefghijklmnopqrstuvwxyz";
    const string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const string digits = "0123456789";
    const string special = "!@#$%^&*()-_=+";
    const string allChars = lower + upper + digits + special;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distAll(0, allChars.length() - 1);

    string newPassword = "";
    // Guarantee at least one type of each character (simple approach: just pick random from all, usually works well for length > 12)
    for (int i = 0; i < length; ++i) {
        newPassword += allChars[distAll(gen)];
    }
    return newPassword;
}

// Function to analyze the password and print its strength
void analyzePassword(const string& password) {
    if (isCommonPassword(password)) {
        setConsoleColor(12); // Red
        cout << "\nPassword Strength: VERY WEAK (Commonly used password!)\n";
        setConsoleColor(7);  // Default White
        cout << "- Suggestion: Use a unique combination of words or characters.\n";
        return;
    }

    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;
    bool hasSpecial = false;
    int charsetSize = 0;

    for (char ch : password) {
        if (isupper(ch)) hasUpper = true;
        else if (islower(ch)) hasLower = true;
        else if (isdigit(ch)) hasDigit = true;
        else hasSpecial = true;
    }

    if (hasLower) charsetSize += 26;
    if (hasUpper) charsetSize += 26;
    if (hasDigit) charsetSize += 10;
    if (hasSpecial) charsetSize += 32;

    int score = 0;
    if (password.length() >= 8) score++;
    if (hasUpper) score++;
    if (hasLower) score++;
    if (hasDigit) score++;
    if (hasSpecial) score++;

    cout << "\n--- Analysis ---\n";
    if (password.length() < 8) cout << "- Add more characters (min 8).\n";
    if (!hasUpper) cout << "- Add an uppercase letter.\n";
    if (!hasLower) cout << "- Add a lowercase letter.\n";
    if (!hasDigit) cout << "- Add a number.\n";
    if (!hasSpecial) cout << "- Add a special character (e.g., !, @, #).\n";

    double entropy = password.length() * log2(charsetSize == 0 ? 1 : charsetSize);
    cout << "- Complexity Score (Entropy): " << (int)entropy << " bits\n";
    cout << "- Estimated time to crack: " << estimateTimeToCrack(entropy) << "\n";

    cout << "\nPassword Strength: ";
    bool isWeakOrMedium = false;

    if (score < 3 || password.length() < 6) {
        setConsoleColor(12); // Red
        cout << "WEAK\n";
        isWeakOrMedium = true;
    }
    else if (score < 5 || password.length() < 8) {
        setConsoleColor(14); // Yellow
        cout << "MEDIUM\n";
        isWeakOrMedium = true;
    }
    else {
        setConsoleColor(10); // Green
        cout << "STRONG\n";
    }
    setConsoleColor(7); // Reset to default

    // Offer to generate a strong password if theirs wasn't strong enough
    if (isWeakOrMedium) {
        cout << "\nWould you like me to generate a strong 16-character password for you? (y/n): ";
        char choice = _getch();
        cout << choice << "\n";
        if (tolower(choice) == 'y') {
            string securePass = generateStrongPassword();
            cout << "Generated Password: ";
            setConsoleColor(10); // Green
            cout << securePass << "\n";
            setConsoleColor(7);
            cout << "(Make sure to save it safely!)\n";
        }
    }
}

int main() {
    cout << "=== Advanced Password Strength Analyzer ===\n";

    while (true) {
        cout << "\nEnter a password to analyze (or press Enter on an empty line to quit): ";
        string password = getHiddenPassword();

        if (password.empty() || password == "exit") {
            break;
        }

        analyzePassword(password);
    }

    return 0;
}