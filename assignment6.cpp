// Include input/output stream library for cin and cout
#include <iostream>
// Include string library to use string data type
#include <string>
// Use standard namespace to avoid writing std:: before cout, cin, etc.
using namespace std;

// Function to verify email address
// Takes a string email as parameter and returns true if valid, false if invalid
bool verifyEmail(string email)
{
    // Initialize variables to store positions of @ and dot
    int atPos = -1, dotPos = -1;

    // Loop through each character in the email string
    for (int i = 0; i < email.length(); i++)
    {
        // Check if current character is @
        if (email[i] == '@')
        {
            // If we already found an @ before (atPos is not -1), email has multiple @
            if (atPos != -1)
                return false; // Multiple @ symbols - invalid
            // Store the position of @ symbol
            atPos = i;
        }
    }

    // Check if @ exists and is not at the beginning (position 0) or end of email
    // Example: @test.com or test@ would be invalid
    if (atPos <= 0 || atPos >= email.length() - 1)
        return false;

    // Find the position of dot (.) after the @ symbol
    // Loop starts from position after @ (atPos + 1)
    for (int i = atPos + 1; i < email.length(); i++)
    {
        // Check if current character is a dot
        if (email[i] == '.')
        {
            // Store the position of the first dot after @
            dotPos = i;
            // Exit loop after finding first dot
            break;
        }
    }

    // Check if dot exists after @, not immediately after @ (like test@.com)
    // and not at the end of email (like test@domain.)
    if (dotPos <= atPos + 1 || dotPos >= email.length() - 1)
        return false;

    // If all checks pass, email is valid
    return true;
}

// Function to verify password strength
// Takes a string password as parameter and returns true if strong, false if weak
bool verifyPassword(string password)
{
    // Check if password length is less than 8 characters
    if (password.length() < 8)
        return false;

    // Initialize boolean flags to check for different character types
    bool hasUpper = false;   // Does password have uppercase letter?
    bool hasLower = false;   // Does password have lowercase letter?
    bool hasDigit = false;   // Does password have digit (0-9)?
    bool hasSpecial = false; // Does password have special character?

    // Loop through each character in the password
    for (int i = 0; i < password.length(); i++)
    {
        // Check if character is uppercase (A-Z)
        // ASCII values: A=65 to Z=90
        if (password[i] >= 'A' && password[i] <= 'Z')
            hasUpper = true;

        // Check if character is lowercase (a-z)
        // ASCII values: a=97 to z=122
        else if (password[i] >= 'a' && password[i] <= 'z')
            hasLower = true;

        // Check if character is a digit (0-9)
        // ASCII values: 0=48 to 9=57
        else if (password[i] >= '0' && password[i] <= '9')
            hasDigit = true;

        // If it's not uppercase, lowercase, or digit, it must be special character
        else
            hasSpecial = true;
    }

    // Password is strong only if ALL four conditions are true
    // && means AND - all conditions must be true
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

// Function to verify age
// Parameters: birth date (year, month, day) and minimum age requirement
// Returns true if age is valid and meets minimum requirement
bool verifyAge(int birthYear, int birthMonth, int birthDay, int minAge)
{
    // Set current date (hardcoded for this program)
    int currentYear = 2025;
    int currentMonth = 10;
    int currentDay = 17;

    // Validate birth year is between 1900 and current year
    if (birthYear < 1900 || birthYear > currentYear)
        return false;

    // Validate birth month is between 1 (January) and 12 (December)
    if (birthMonth < 1 || birthMonth > 12)
        return false;

    // Validate birth day is between 1 and 31
    if (birthDay < 1 || birthDay > 31)
        return false;

    // Calculate age by subtracting birth year from current year
    int age = currentYear - birthYear;

    // Adjust age if birthday hasn't occurred yet this year
    // If current month is before birth month, birthday hasn't happened
    // OR if same month but current day is before birth day
    if (currentMonth < birthMonth ||
        (currentMonth == birthMonth && currentDay < birthDay))
    {
        // Subtract 1 from age because birthday hasn't occurred yet
        age--;
    }

    // Check if calculated age meets or exceeds minimum age requirement
    // >= means greater than or equal to
    return age >= minAge;
}

// Main function - program execution starts here
int main()
{
    // Declare variables to store user input
    string email, password;       // String variables for email and password
    int year, month, day, minAge; // Integer variables for date and age

    // Display program header
    cout << "===== VERIFICATION SYSTEM =====" << endl
         << endl;

    // Email Verification Loop
    // while(true) creates an infinite loop that only exits with break
    while (true)
    {
        // Ask user to enter email
        cout << "Enter email: ";
        // Read email input from user
        cin >> email;

        // Call verifyEmail function to check if email is valid
        if (verifyEmail(email))
        {
            // If valid, display success message
            cout << "Email is VALID\n"
                 << endl;
            // Break exits the while loop and continues to next section
            break;
        }
        else
        {
            // If invalid, display error message
            cout << "Email is INVALID - Please try again\n"
                 << endl;
            // Loop continues, asking for email again
        }
    }

    // Password Verification Loop
    // Same structure as email loop
    while (true)
    {
        // Ask user to enter password
        cout << "Enter password: ";
        // Read password input from user
        cin >> password;

        // Call verifyPassword function to check if password is strong
        if (verifyPassword(password))
        {
            // If strong, display success message
            cout << "Password is STRONG\n"
                 << endl;
            // Exit loop and continue to age verification
            break;
        }
        else
        {
            // If weak, display error message
            cout << "Password is WEAK - Please try again\n"
                 << endl;
            // Loop continues, asking for password again
        }
    }

    // Age Verification Loop
    while (true)
    {
        // Ask user to enter birth year
        cout << "Enter birth year: ";
        // Read year as integer
        cin >> year;

        // Ask user to enter birth month
        cout << "Enter birth month: ";
        // Read month as integer
        cin >> month;

        // Ask user to enter birth day
        cout << "Enter birth day: ";
        // Read day as integer
        cin >> day;

        // Ask user to enter minimum age requirement
        cout << "Enter minimum age: ";
        // Read minimum age as integer
        cin >> minAge;

        // Call verifyAge function with all parameters
        if (verifyAge(year, month, day, minAge))
        {
            // If age is valid and meets requirement, display success
            cout << "Age is VALID" << endl;
            // Exit loop - all verifications complete
            break;
        }
        else
        {
            // If age is invalid or doesn't meet requirement, display error
            cout << "Age is INVALID - Please try again\n"
                 << endl;
            // Loop continues, asking for birth date again
        }
    }

    // Display final success message when all verifications pass
    cout << "\n===== All verifications PASSED! =====" << endl;

    // Return 0 indicates successful program execution
    return 0;
}