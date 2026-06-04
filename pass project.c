
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 50
#define MAX_FIELD_LENGTH 50
#define SHIFT 3  // Caesar cipher shift value

// Linked List Node for storing password entries
typedef struct PasswordNode {
    char service[MAX_FIELD_LENGTH];
    char id[MAX_FIELD_LENGTH];
    char encryptedPassword[MAX_FIELD_LENGTH];
    struct PasswordNode *next;
} PasswordNode;

// Global Variables
char MasterKey[MAX_KEY_LENGTH] = "Rishi@123";
PasswordNode *head = NULL;  // Initialize the password list as empty

// Function Declarations
void AskForMasterKey();
void ShowPasswords();
void AddPassword();
void EditPassword();
void DeletePassword();
void ChangeMasterKey();
void SavePasswords();
void LoadPasswords();
void ClearScreen();
void WaitKey();
void MenuPasswords();
void MenuSettings();
void DisplayAdvice();
void EncryptPassword(const char *password, char *encryptedPassword);
void DecryptPassword(const char *encryptedPassword, char *decryptedPassword);
int ValidatePassword(const char *password);
int IsPasswordUnique(const char *password);

// Main Program
int main() {
    // Prompt to set or validate the master key
    if (strcmp(MasterKey, "") == 0) {
        printf("Set a Master Key: ");
        scanf("%s", MasterKey);
    } else {
        AskForMasterKey();  // Validate the Master Key
    }

    LoadPasswords();  // Load stored passwords from file

    while (1) {
        ClearScreen();
        printf("##########################\n");
        printf("| ChaveLocker 0.3 | 2024 | \n");
        printf("##########################\n");
        printf("1- Manage Passwords\n");
        printf("2- Settings\n");
        printf("3- Advice\n");
        printf("4- Exit\n");


        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                MenuPasswords();
                break;
            case 2:
                MenuSettings();
                break;
            case 3:
                DisplayAdvice();
                break;
            case 4:
                SavePasswords();
                return 0;
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}

// Function Definitions

// Ask for the Master Key
void AskForMasterKey() {
    char input[MAX_KEY_LENGTH];
    int attempts = 0;

    while (attempts < 3) {
        printf("Enter the Master Key: ");
        scanf("%s", input);

        if (strcmp(input, MasterKey) == 0) {
            return;  // Master Key is correct
        } else {
            printf("Incorrect Master Key Try again go to advice\n");
            attempts++;
        }
    }
    printf("Too many failed attempts. Exiting program.\n");
    exit(1);
}

// Show all stored passwords
void ShowPasswords() {
    if (head == NULL) {  // Check if the list is empty
        printf("\nNo passwords found in the system.\n");
        return;
    }

    PasswordNode *temp = head;
    printf("\nStored Passwords:\n");
    while (temp != NULL) {
        char decryptedPassword[MAX_FIELD_LENGTH];
        DecryptPassword(temp->encryptedPassword, decryptedPassword);
        printf("Service: %s | ID: %s | Password: %s\n", temp->service, temp->id, decryptedPassword);
        temp = temp->next;
    }
}

// Add a new password entry
void AddPassword() {
    PasswordNode *newNode = (PasswordNode *)malloc(sizeof(PasswordNode));

    printf("Enter Service/Website: ");
    scanf("%s", newNode->service);
    printf("Enter ID: ");
    scanf("%s", newNode->id);

    char password[MAX_FIELD_LENGTH];
    while (1) {
        printf("Enter Password: ");
        scanf("%s", password);

        // Validate the password
        if (ValidatePassword(password) && IsPasswordUnique(password)) {
            break;
        } else {
            printf("Password must contain numbers, special characters, alphabets and must be unique and not repeated\n");
        }
    }

    // Encrypt the password before storing it
    EncryptPassword(password, newNode->encryptedPassword);

    newNode->next = head;
    head = newNode;

    printf("Password added successfully.\n");
}

// Edit an existing password entry
void EditPassword() {
    ShowPasswords();

    char service[MAX_FIELD_LENGTH];
    printf("Enter the service name to edit: ");
    scanf("%s", service);

    PasswordNode *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->service, service) == 0) {
            printf("Editing service '%s' - Current ID: %s\n", temp->service, temp->id);
            char newPassword[MAX_FIELD_LENGTH];
            while (1) {
                printf("Enter new Password: ");
                scanf("%s", newPassword);

                // Validate the password
                if (ValidatePassword(newPassword) && IsPasswordUnique(newPassword)) {
                    break;
                } else {
                    printf("Password must contain numbers, special characters, alphabets and must be unique and not repeated\n");
                }
            }
            EncryptPassword(newPassword, temp->encryptedPassword);
            printf("Password updated successfully.\n");
            return;
        }
        temp = temp->next;
    }

    printf("Service not found.\n");
}

// Delete an existing password entry
void DeletePassword() {
    ShowPasswords();

    char service[MAX_FIELD_LENGTH];
    printf("Enter the service name to delete: ");
    scanf("%s", service);

    PasswordNode *temp = head;
    PasswordNode *prev = NULL;
    while (temp != NULL) {
        if (strcmp(temp->service, service) == 0) {
            if (prev == NULL) {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("Password deleted successfully.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Service not found.\n");
}

// Change the Master Key
void ChangeMasterKey() {
    char newMasterKey[MAX_KEY_LENGTH];
    printf("Enter a new Master Key: ");
    scanf("%s", newMasterKey);

    strcpy(MasterKey, newMasterKey);
    printf("Master Key updated successfully.\n");
}

// Save passwords to a file
void SavePasswords() {
    FILE *file = fopen("passwords.dat", "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    PasswordNode *temp = head;
    while (temp != NULL) {
        fprintf(file, "%s|%s|%s\n", temp->service, temp->id, temp->encryptedPassword);
        temp = temp->next;
    }

    fclose(file);
    printf("Passwords saved to file.\n");
}

// Load passwords from a file
void LoadPasswords() {
    FILE *file = fopen("passwords.dat", "r");
    if (file == NULL) {
        return; // No previous data found
    }

    char line[150];
    while (fgets(line, sizeof(line), file)) {
        PasswordNode *newNode = (PasswordNode *)malloc(sizeof(PasswordNode));

        sscanf(line, "%49[^|]|%49[^|]|%49s", newNode->service, newNode->id, newNode->encryptedPassword);

        newNode->next = head;
        head = newNode;
    }

    fclose(file);
}

// Clear the screen
void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Wait for key press
void WaitKey() {
    printf("Press Enter to continue...");
    getchar();
    getchar();  // Wait for a key press
}

// Menu for managing passwords
void MenuPasswords() {
    int option;
    while (1) {
        printf("\n1- Show Passwords\n");
        printf("2- Add Password\n");
        printf("3- Edit Password\n");
        printf("4- Delete Password\n");
        printf("5- Go Back\n");

        scanf("%d", &option);

        switch (option) {
            case 1:
                ShowPasswords();
                break;
            case 2:
                AddPassword();
                break;
            case 3:
                EditPassword();
                break;
            case 4:
                DeletePassword();
                break;
            case 5:
                return;
            default:
                printf("Invalid option, please try again.\n");
        }
        WaitKey();
    }
}

// Menu for settings
void MenuSettings() {
    int option;
    while (1) {
        printf("\n1- Change Master Key\n");
        printf("2- Go Back\n");

        scanf("%d", &option);

        switch (option) {
            case 1:
                ChangeMasterKey();
                break;
            case 2:
                return;
            default:
                printf("Invalid option, please try again.\n");
        }
    }
}

// Display advice on master key security
void DisplayAdvice() {
    printf("\nMaster Key Security Advice:\n");
    printf("- Use a long, complex master key with a mix of letters, numbers, and special characters.\n");
    printf("- Avoid using common phrases or easily guessable patterns.\n");
    printf("- Consider using a passphrase (a sequence of random words) for added security.\n");
        WaitKey();
}

// Simple Caesar cipher encryption
void EncryptPassword(const char *password, char *encryptedPassword) {
    int i = 0;
    while (password[i] != '\0') {
        encryptedPassword[i] = password[i] + SHIFT;
        i++;
    }
    encryptedPassword[i] = '\0';
}

// Simple Caesar cipher decryption
void DecryptPassword(const char *encryptedPassword, char *decryptedPassword) {
    int i = 0;
    while (encryptedPassword[i] != '\0') {
        decryptedPassword[i] = encryptedPassword[i] - SHIFT;
        i++;
    }
    decryptedPassword[i] = '\0';
}

// Validate the password
int ValidatePassword(const char *password) {
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    int i = 0;
    while (password[i] != '\0') {
        if (isupper(password[i])) hasUpper = 1;
        if (islower(password[i])) hasLower = 1;
        if (isdigit(password[i])) hasDigit = 1;
        if (ispunct(password[i])) hasSpecial = 1;
        i++;
    }
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

// Check if the new password is unique
int IsPasswordUnique(const char *password) {
    char encryptedPassword[MAX_FIELD_LENGTH];
    EncryptPassword(password, encryptedPassword);

    PasswordNode *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->encryptedPassword, encryptedPassword) == 0) {
            return 0;  // Password is not unique
        }
        temp = temp->next;
    }
    return 1;  // Password is unique
}
